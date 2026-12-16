#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

#include "data_loader.h"

using namespace std;

Course* findCourse(
    vector<Course*>& courses,
    string courseName)
{
    for (Course* course : courses)
    {
        if (course->getName() == courseName)
        {
            return course;
        }
    }

    return nullptr;
}

void loadData(vector<Course*>& courses)
{
    ifstream infile("data.txt");
    string line;

    while(getline(infile, line))
    {
        if(line.empty())
        {
            continue;
        }

        stringstream ss(line);

        string type;
        string courseName;
        string title;
        string difficultyStr;
        string date;
        string time;
        string endTime;

        getline(ss, type, ',');
        getline(ss, courseName, ',');
        getline(ss, title, ',');
        getline(ss, difficultyStr, ',');
        getline(ss, date, ',');
        getline(ss, time, ',');
        getline(ss, endTime, ',');

        int difficulty = stoi(difficultyStr);

        Task* task = nullptr;

        if(type == "exam")
        {
            task = new Exam(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else if(type == "quiz")
        {
            task = new Quiz(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else if(type == "project")
        {
            task = new Project(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else if(type == "assignment")
        {
            task = new Assignment(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else
        {
            continue;
        }

        Course* course =
            findCourse(courses, courseName);

        if(course == nullptr)
        {
            course = new Course(courseName);
            courses.push_back(course);
        }

        task->setEndTime(endTime); // Set the end time for the task
        course->addTask(task);
    }

    infile.close();
}