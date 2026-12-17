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

    Task* findTask(int id);              // nullptr if this course does not have it
    Task* removeTask(int id);            // detaches it (caller now owns it), nullptr if not found
    bool replaceTask(int id, Task* t);   // swaps it in the same position and deletes the old one

    string printCourse();

    ~Course();
    Course(const Course&) = delete;     // prevents double delete on copy
    Course& operator=(const Course&) = delete;

};

// ---- helpers that work on the whole list of courses ----
Course* findCourse(vector<Course*>& courses, const string& name);
Course* getOrCreateCourse(vector<Course*>& courses, const string& name);
Task* findTaskById(vector<Course*>& courses, int id);
bool deleteTaskById(vector<Course*>& courses, int id);   // also drops the course if it is now empty
bool replaceTaskById(vector<Course*>& courses, int id, Task* replacement); // handles a changed course too

#endif