#include "task.h"

int Task::_nextId = 1;

Task::Task(string courseName,
            string name,
            int difficulty,
           string date,
           string time)
{
    _id = _nextId++;
    _courseName = courseName;
    _name = name;
    _difficulty = difficulty;
    _date = date;
    _time = time;
    _planned = false;
}

// Factory Method -- the one place that maps a type name to a class
Task* Task::create(const string& type, const string& courseName,
                   const string& name, int difficulty,
                   const string& date, const string& time)
{
    if (type == "assignment") return new Assignment(courseName, name, difficulty, date, time);
    if (type == "quiz")       return new Quiz(courseName, name, difficulty, date, time);
    if (type == "exam")       return new Exam(courseName, name, difficulty, date, time);
    if (type == "project")    return new Project(courseName, name, difficulty, date, time);
    return nullptr;
}

// ---------------------------------------------------------------------------
// STUDY PLAN ALGORITHM  --  edit this function to change how early work starts.
// Returns the BUFFER: number of days before the due date the work begins.
//     difficulty 1-3  -> 1 day before
//     difficulty 4-7  -> 2 days before
//     difficulty 8-10 -> 3 days before
// ---------------------------------------------------------------------------
int Task::worktime() const
{
    int buffer;

    if (_difficulty <= 3)
    {
        buffer = 1;
    }
    else if (_difficulty <= 7)
    {
        buffer = 2;
    }
    else
    {
        buffer = 3;
    }

    return buffer;
}

string Exam::print() const {
    string output = "";
    output += _name + "," + to_string(_difficulty) + "," + _date + "," + _time;
    return output;
    };

string Quiz::print() const {
    string output = "";
    output += _name + "," + to_string(_difficulty) + "," + _date + "," + _time;
    return output;
    };

string Project::print() const {
    string output = "";
    output += _name + "," + to_string(_difficulty) + "," + _date + "," + _time;
    return output;
    };

string Assignment::print() const{
    string output = "";
    output += _name + "," + to_string(_difficulty) + "," + _date + "," + _time;
    return output;
    };
