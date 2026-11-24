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