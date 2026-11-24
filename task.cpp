#include "task.h"

Task::Task(string courseName, 
            string name, 
            int difficulty, 
           string date, 
           string time)
{
    _courseName = courseName;
    _name = name;
    _difficulty = difficulty;
    _date = date;
    _time = time;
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