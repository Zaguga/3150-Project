#include "course.h"

Course::Course(string courseName)
{
    _courseName = courseName;
}

void Course::addTask(Task* task)
{
    _tasks.push_back(task);
}

string Course::getName()
{
    return _courseName;
}

int Course::getTaskCount()
{
    return _tasks.size();
}

vector<Task*> Course::getTasks()
{
    return _tasks;
}

Task* Course::findTask(int id)
{
    for (Task* task : _tasks)
    {
        if (task->getId() == id)
        {
            return task;
        }
    }

    return nullptr;
}

Task* Course::removeTask(int id)
{
    for (size_t i = 0; i < _tasks.size(); i++)
    {
        if (_tasks[i]->getId() == id)
        {
            Task* task = _tasks[i];
            _tasks.erase(_tasks.begin() + i);
            return task;
        }
    }

    return nullptr;
}

bool Course::replaceTask(int id, Task* t)
{
    for (size_t i = 0; i < _tasks.size(); i++)
    {
        if (_tasks[i]->getId() == id)
        {
            delete _tasks[i];
            _tasks[i] = t;
            return true;
        }
    }

    return false;
}

string Course::printCourse()
{
    string output = "";

    output += "Course: " + _courseName + "\n";

    for (Task* task : _tasks)
    {
        output += task->print();
        output += "\n";
    }

    return output;
}

Course::~Course()
{
    for (Task* task : _tasks)
    {
        delete task; // virtual ~Task() makes this call the right subclass destructor
    }
}

// ---------------------------------------------------------------------------
// helpers that work on the whole list of courses
// ---------------------------------------------------------------------------

Course* findCourse(vector<Course*>& courses, const string& name)
{
    for (Course* course : courses)
    {
        if (course->getName() == name)
        {
            return course;
        }
    }

    return nullptr;
}

Course* getOrCreateCourse(vector<Course*>& courses, const string& name)
{
    Course* course = findCourse(courses, name);

    if (course == nullptr)
    {
        course = new Course(name);
        courses.push_back(course);
    }

    return course;
}

Task* findTaskById(vector<Course*>& courses, int id)
{
    for (Course* course : courses)
    {
        Task* task = course->findTask(id);

        if (task != nullptr)
        {
            return task;
        }
    }

    return nullptr;
}

bool deleteTaskById(vector<Course*>& courses, int id)
{
    for (size_t i = 0; i < courses.size(); i++)
    {
        Task* task = courses[i]->removeTask(id);

        if (task == nullptr)
        {
            continue;
        }

        delete task;

        // a course only exists because it has tasks (that is how data.txt is loaded),
        // so remove it when its last task is deleted
        if (courses[i]->getTaskCount() == 0)
        {
            delete courses[i];
            courses.erase(courses.begin() + i);
        }

        return true;
    }

    return false;
}

bool replaceTaskById(vector<Course*>& courses, int id, Task* replacement)
{
    for (size_t i = 0; i < courses.size(); i++)
    {
        Course* course = courses[i];

        if (course->findTask(id) == nullptr)
        {
            continue;
        }

        // same course: swap in place so the task keeps its position
        if (course->getName() == replacement->getCourseName())
        {
            return course->replaceTask(id, replacement);
        }

        // moved to a different course
        delete course->removeTask(id);

        if (course->getTaskCount() == 0)
        {
            delete course;
            courses.erase(courses.begin() + i);
        }

        getOrCreateCourse(courses, replacement->getCourseName())->addTask(replacement);
        return true;
    }

    return false;
}
