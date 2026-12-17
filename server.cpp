#include "crow/app.h"
#include "crow/middlewares/cors.h"

#include "course.h"
#include "serializer.h"
#include "data_loader.h"

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

// ---------------------------------------------------------------------------
// Helpers shared by "add task" and "edit task"
// To add a new task field: add it to TaskFields, fieldsOf(), readFields() and makeTask() here,
// then to data_loader.cpp (load/save) and serializer.cpp (json) -- nothing else on the backend.
// ---------------------------------------------------------------------------

struct TaskFields
{
    string type;
    string courseName;
    string name;
    string date;
    string time;
    string endTime;
    int difficulty = 1;
    bool planned = false;
};

// the current values of an existing task
static TaskFields fieldsOf(const Task* task)
{
    TaskFields f;
    f.type = task->getType();
    f.courseName = task->getCourseName();
    f.name = task->getName();
    f.date = task->getDate();
    f.time = task->getTime();
    f.endTime = task->getEndTime();
    f.difficulty = task->getDifficulty();
    f.planned = task->isPlanned();
    return f;
}

// json values win; anything the json does not mention keeps its value from `defaults`
static TaskFields readFields(const json& body, const TaskFields& defaults)
{
    TaskFields f;
    f.type = body.value("type", defaults.type);
    f.courseName = body.value("courseName", defaults.courseName);
    f.name = body.value("name", defaults.name);
    f.date = body.value("date", defaults.date);
    f.time = body.value("time", defaults.time);
    f.endTime = body.value("endTime", defaults.endTime);
    f.difficulty = body.value("difficulty", defaults.difficulty);
    f.planned = body.value("planned", defaults.planned);
    return f;
}

// commas and line breaks would break the data.txt format
static bool hasBadChars(const string& s)
{
    return s.find_first_of(",\r\n") != string::npos;
}

// returns an error message, or "" when the fields are fine
static string validate(const TaskFields& f)
{
    if (f.name.empty() || f.courseName.empty())
    {
        return "Name and course are required";
    }

    if (hasBadChars(f.name) || hasBadChars(f.courseName))
    {
        return "Name and course cannot contain commas or line breaks";
    }

    return "";
}

// nullptr if the type is unknown
static Task* makeTask(const TaskFields& f)
{
    Task* task = Task::create(f.type, f.courseName, f.name, f.difficulty, f.date, f.time);

    if (task != nullptr)
    {
        task->setEndTime(f.endTime);
        task->setPlanned(f.planned);
    }

    return task;
}

int main()
{
    vector<Course*> courses;

    loadData(courses);

    //crow::SimpleApp app;
    crow::App<crow::CORSHandler> app;
    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors.global()
        .origin("http://localhost:5173")
        .methods("GET"_method, "POST"_method, "PATCH"_method, "DELETE"_method)
        .headers("Content-Type");

    CROW_ROUTE(app, "/")
    ([]()
    {
        return "Server is running!";
    });

    CROW_ROUTE(app, "/courses")
    ([&courses]()
    {
        return getAllCoursesJson(courses).dump(4);
    });

    // ---- add a task ----
    CROW_ROUTE(app, "/addTask")
    .methods("POST"_method)
    ([&courses](const crow::request& req)
    {
        try
        {
            json body = json::parse(req.body);

            TaskFields fields = readFields(body, TaskFields());

            string error = validate(fields);
            if (!error.empty())
            {
                return crow::response(400, error);
            }

            Task* newTask = makeTask(fields);
            if (newTask == nullptr)
            {
                return crow::response(400, "Invalid task type");
            }

            getOrCreateCourse(courses, fields.courseName)->addTask(newTask);
            saveData(courses);

            return crow::response(200, "Task saved");
        }
        catch (const json::exception& e)
        {
            return crow::response(400, string("Bad request: ") + e.what());
        }
    });

    // ---- edit (PATCH) or delete (DELETE) one task ----
    // PATCH only needs the fields that changed, e.g. {"planned": true} or the whole edit form.
    CROW_ROUTE(app, "/tasks/<int>")
    .methods("PATCH"_method, "DELETE"_method)
    ([&courses](const crow::request& req, int id)
    {
        Task* existing = findTaskById(courses, id);
        if (existing == nullptr)
        {
            return crow::response(404, "Task not found");
        }

        if (req.method == crow::HTTPMethod::Delete)
        {
            deleteTaskById(courses, id);
            saveData(courses);
            return crow::response(200, "Task deleted");
        }

        try
        {
            json body = json::parse(req.body);

            TaskFields fields = readFields(body, fieldsOf(existing));

            string error = validate(fields);
            if (!error.empty())
            {
                return crow::response(400, error);
            }

            Task* replacement = makeTask(fields);
            if (replacement == nullptr)
            {
                return crow::response(400, "Invalid task type");
            }

            // a task's class depends on its type, so an edit builds a new task that keeps the same id
            replacement->setId(id);
            replaceTaskById(courses, id, replacement);
            saveData(courses);

            return crow::response(200, "Task updated");
        }
        catch (const json::exception& e)
        {
            return crow::response(400, string("Bad request: ") + e.what());
        }
    });

    app.port(18080).run();

    return 0;
}
