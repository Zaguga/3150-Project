// serializer.cpp

#include "serializer.h"

#include <vector>

json taskToJson(Task* task)
{
    return {
        {"type", task->getType()},
        {"courseName", task->getCourseName()},
        {"name", task->getName()},
        {"difficulty", task->getDifficulty()},
        {"date", task->getDate()},
        {"time", task->getTime()},
        {"endTime", task->getEndTime()},
        {"id", task->getId()},
        {"planned", task->isPlanned()},
        {"buffer", task->getBuffer()},
        {"workPattern", task->workPattern()}
    };
}

json courseToJson(Course* course)
{
    json j;

    j["name"] = course->getName();

    json tasks = json::array();

    for (Task* task : course->getTasks())
    {
        tasks.push_back(taskToJson(task));
    }

    j["tasks"] = tasks;

    return j;
}

json allCoursesToJson(vector<Course*>& courses)
{
    json result = json::array();

    for (Course* course : courses)
    {
        result.push_back(courseToJson(course));
    }

    return result;
}

json getAllCoursesJson(vector<Course*>& courses)
{
    json result = json::array();

    for (Course* course : courses)
    {
        result.push_back(courseToJson(course));
    }

    return result;
}