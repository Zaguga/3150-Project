#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>

#include "task.h"

using namespace std;

class Course
{
private:
    string _courseName;
    vector<Task*> _tasks;

public:
    Course(string courseName);

    void addTask(Task* task);

    string getName();

    int getTaskCount();

    vector<Task*> getTasks();

    string printCourse();

    ~Course();
    Course(const Course&) = delete;     // prevents double delete on copy
    Course& operator=(const Course&) = delete;

};

#endif