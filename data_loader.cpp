#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

#include "data_loader.h"

using namespace std;

// ---------------------------------------------------------------------------
// data.txt format -- one task per line, loadData() and saveData() below are the
// ONLY two places that know it:
//   type,course,name,difficulty,date,time,endTime,planned,
// (endTime and planned are optional, older files without them still load)
// ---------------------------------------------------------------------------

void loadData(vector<Course*>& courses)
{
    ifstream infile("data.txt");
    string line;

    while(getline(infile, line))
    {
        if(!line.empty() && line.back() == '\r')
        {
            line.pop_back(); // file saved with Windows line endings
        }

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
        string planned;

        getline(ss, type, ',');
        getline(ss, courseName, ',');
        getline(ss, title, ',');
        getline(ss, difficultyStr, ',');
        getline(ss, date, ',');
        getline(ss, time, ',');
        getline(ss, endTime, ',');
        getline(ss, planned, ',');

        int difficulty = 0;

        try
        {
            difficulty = stoi(difficultyStr);
        }
        catch (...)
        {
            continue; // bad line, skip it instead of crashing
        }

        Task* task = Task::create(type, courseName, title, difficulty, date, time);

        if(task == nullptr)
        {
            continue; // unknown task type
        }

        task->setEndTime(endTime);
        task->setPlanned(planned == "1");

        getOrCreateCourse(courses, courseName)->addTask(task);
    }

    infile.close();
}

void saveData(vector<Course*>& courses)
{
    ofstream outfile("data.txt", ios::trunc);

    for (Course* course : courses)
    {
        for (Task* task : course->getTasks())
        {
            outfile << task->getType() << ","
                    << task->getCourseName() << ","
                    << task->getName() << ","
                    << task->getDifficulty() << ","
                    << task->getDate() << ","
                    << task->getTime() << ","
                    << task->getEndTime() << ","
                    << (task->isPlanned() ? 1 : 0) << ","
                    << "\n";
        }
    }
}
