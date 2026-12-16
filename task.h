#ifndef TASK_H
#define TASK_H

#include <string>
#include <iostream>

using namespace std;

// Parent class
class Task {
protected:
    string _courseName; // like CSE3150
    string _name;      // like Homework 1
    int _difficulty;   // 1-5 scale
    string _date;      // like "10/25/2026"
    string _time;      // like "11:59 PM"
    string _endTime;   // optional end time like "13:00", empty = use default length

public:
    Task(string courseName, string name, int difficulty, 
        string date, string time);

    string getCourseName() const {return _courseName;}
    string getName() const {return _name;}
    string getDate() const {return _date;}
    string getTime() const {return _time;}
    string getEndTime() const {return _endTime;}
    void setEndTime(const string& endTime) {_endTime = endTime;}
    int getDifficulty() const {return _difficulty;}


    // Pure virtual functions -- not defined at all in task class, must be defined in subclasses
    virtual double worktime() const = 0;
    virtual string print() const = 0;
    virtual string getType() const = 0;

    // Virtual destructor to ensure proper cleanup of derived classes
    virtual ~Task() {} 
};

// Assignment subclass
class Assignment : public Task {
public:
    Assignment(string courseName, string name, int difficulty,
               string date, string time)
        : Task(courseName, name, difficulty,
               date, time) {}


    double worktime() const override {
        return _difficulty;
    }

    string print() const override;
    string getType() const override {
        return "assignment";
    }
};

// Quiz subclass
class Quiz : public Task {
public:
    Quiz(string courseName, string name, int difficulty,
         string date, string time)
        : Task(courseName, name, difficulty,
               date, time) {}


    double worktime() const override {
        return _difficulty;
    }

    string print() const override;
    string getType() const override {
        return "quiz";
    }
};

// Exam subclass
class Exam : public Task {
public:
    Exam(string courseName, string name, int difficulty,
         string date, string time)
        : Task(courseName, name, difficulty,
               date, time) {}


    double worktime() const override {
        return _difficulty;
    }

    string print() const override;
    string getType() const override {
        return "exam";
    }
};

// Project subclass
class Project : public Task {
public:
    Project(string courseName, string name, int difficulty,
            string date, string time)
        : Task(courseName, name, difficulty,
               date, time) {}


    double worktime() const override {
        return _difficulty;
    }

    string print() const override;
    string getType() const override {
        return "project";
    }

};



#endif