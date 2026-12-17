#ifndef TASK_H
#define TASK_H

#include <string>
#include <iostream>

using namespace std;

// Parent class
class Task {
protected:
    int _id;            // unique while the server is running (NOT saved in data.txt)
    string _courseName; // like CSE3150
    string _name;       // like Homework 1
    int _difficulty;    // 1-10 scale
    string _date;       // like "2026-10-25"
    string _time;       // like "23:59"
    string _endTime;    // optional end time like "13:00", empty = use default length
    bool _planned;      // true = a grey work card for this task is shown on the calendar

    static int _nextId;

public:
    Task(string courseName, string name, int difficulty,
        string date, string time);

    // ---- Factory Method ------------------------------------------------
    // Builds the right subclass from its type name ("exam", "quiz", ...).
    // Returns nullptr for an unknown type. This is the ONLY place that maps a
    // type name to a class, so a new kind of task = one new line in Task::create (task.cpp).
    static Task* create(const string& type, const string& courseName,
                        const string& name, int difficulty,
                        const string& date, const string& time);

    int getId() const {return _id;}
    void setId(int id) {_id = id;}
    string getCourseName() const {return _courseName;}
    string getName() const {return _name;}
    string getDate() const {return _date;}
    string getTime() const {return _time;}
    string getEndTime() const {return _endTime;}
    void setEndTime(const string& endTime) {_endTime = endTime;}
    int getDifficulty() const {return _difficulty;}
    bool isPlanned() const {return _planned;}
    void setPlanned(bool planned) {_planned = planned;}

    // ---- Study plan ----------------------------------------------------
    // BUFFER = how many days before the due date the work for this task starts.
    // Edit worktime() (in task.cpp) to change the algorithm for every task type.
    // A subclass can override it if one type ever needs its own rule.
    virtual int worktime() const;
    int getBuffer() const {return worktime();}

    // How the work days are laid out between (due date - buffer) and the due date:
    //   "single" = one work day, "daily" = a work day on every day up until the due date.
    virtual string workPattern() const {return "daily";}

    // Pure virtual functions -- not defined at all in task class, must be defined in subclasses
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

    // an assignment gets ONE work day, not a work day every day
    string workPattern() const override {
        return "single";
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

    string print() const override;
    string getType() const override {
        return "project";
    }

};

#endif
