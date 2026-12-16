#include "crow/app.h"
#include "crow/middlewares/cors.h"

#include "course.h"
#include "serializer.h"
#include "data_loader.h"

#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main()
{
    vector<Course*> courses;

    loadData(courses);

    //crow::SimpleApp app;
    crow::App<crow::CORSHandler> app;
    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors.global()
        .origin("http://localhost:5173")
        .methods("GET"_method, "POST"_method)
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

    CROW_ROUTE(app, "/addTask")
    .methods("POST"_method)
    ([&courses](const crow::request& req)
    {
        auto body = nlohmann::json::parse(req.body);

        std::string type = body["type"];
        std::string name = body["name"];
        int difficulty = body["difficulty"];
        std::string date = body["date"];
        std::string time = body["time"];
        std::string endTime = body.value("endTime", ""); // optional field
        std::string courseName = body["courseName"];

        // debugging
        std::cout << req.body << std::endl;
        std::cout << body.dump(4) << std::endl;
        //debugging

         Task* newTask = nullptr;

         if (type == "assignment") {
            newTask = new Assignment(courseName, name, difficulty, date, time);
         }
         else if (type == "quiz") {
            newTask = new Quiz(courseName, name, difficulty, date, time);
         }
         else if (type == "exam") {
            newTask = new Exam(courseName, name, difficulty, date, time);
         }
         else if (type == "project") {
            newTask = new Project(courseName, name, difficulty, date, time);
         }
         else {
            return crow::response(400, "Invalid task type");
         }

         Course* targetCourse = nullptr;
         for (Course* course : courses) {
            if (course->getName() == courseName) {
                targetCourse = course;
                break;
            }
         }
         if (targetCourse == nullptr) {
            targetCourse = new Course(courseName);
            courses.push_back(targetCourse);
         }

         newTask->setEndTime(endTime); // Set the end time for the task
         targetCourse->addTask(newTask);
        

        std::ofstream file("data.txt", std::ios::app);

        file
            << type << ","
            << courseName << ","
            << name << ","
            << difficulty << ","
            << date << ","
            << time << ","
            << endTime << ","
            << std::endl;

        return crow::response(200, "Task saved");
    });

    app.port(18080).run();

    return 0;
}


