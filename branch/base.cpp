
#include <iostream>
#include <string>
using namespace std;

// Parent class
class Task {
protected:
    string _className; // like CSE3150
    string _name;      // like Homework 1
    int _difficulty;   // 1-5 scale
    string _date;      // like "10/25/2026"
    string _time;      // like "11:59 PM"
    string _color;     // like "Blue"

public:
    Task(string className, string name, int difficulty, 
        string date, string time, string color)
        : _className(className), _name(name),
          _difficulty(difficulty), _date(date),
          _time(time), _color(color) {}

    string getClassName() const {return _className;}
    string getName() const {return _name;}
    string getDate() const {return _date;}
    string getTime() const {return _time;}

    // overriden by setting color in the constructor of each subclass
    virtual string getColor() const {
        return _color;
    }

    // Pure virtual functions -- not defined at all in task class, must be defined in subclasses
    virtual double worktime() const = 0;
    virtual string print() const = 0;

    // Virtual destructor to ensure proper cleanup of derived classes
    virtual ~Task() {} 
};

// Assignment subclass
class Assignment : public Task {
public:
    Assignment(string className, string name, int difficulty,
               string date, string time)
        : Task(className, name, difficulty,
               date, time, "Blue") {}

    string getColor() const override {
        return "Blue";
    }

    double worktime() const override {
        return _difficulty;
    }

    string print() const {
        cout << "Class: " + _className + "\n" 
             << "Name: " + _name + "\n" 
             << "Difficulty: " + to_string(_difficulty) + "\n"
             << "Date: " + _date + "\n" 
             << "Time: " + _time + "\n"
             << "Color: " + _color << endl;
    };
};

// Quiz subclass
class Quiz : public Task {
public:
    Quiz(string className, string name, int difficulty,
         string date, string time)
        : Task(className, name, difficulty,
               date, time, "Yellow") {}

    string getColor() const override {
        return "Yellow";
    }

    double worktime() const override {
        return _difficulty;
    }

    string print() const {
        cout << "Class: " + _className + "\n" 
             << "Name: " + _name + "\n" 
             << "Difficulty: " + to_string(_difficulty) + "\n"
             << "Date: " + _date + "\n" 
             << "Time: " + _time + "\n"
             << "Color: " + _color << endl;
    };
};

// Exam subclass
class Exam : public Task {
public:
    Exam(string className, string name, int difficulty,
         string date, string time)
        : Task(className, name, difficulty,
               date, time, "Red") {}

    string getColor() const override {
        return "Red";
    }

    double worktime() const override {
        return _difficulty;
    }

    string print() const {
        cout << "Class: " + _className + "\n" 
             << "Name: " + _name + "\n" 
             << "Difficulty: " + to_string(_difficulty) + "\n"
             << "Date: " + _date + "\n" 
             << "Time: " + _time + "\n"
             << "Color: " + _color << endl;
    };
};

// Project subclass
class Project : public Task {
public:
    Project(string className, string name, int difficulty,
            string date, string time)
        : Task(className, name, difficulty,
               date, time, "Green") {}

    string getColor() const override {
        return "Green";
    }

    double worktime() const override {
        return _difficulty;
    }

    string print() const {
        cout << "Class: " + _className + "\n" 
             << "Name: " + _name + "\n" 
             << "Difficulty: " + to_string(_difficulty) + "\n"
             << "Date: " + _date + "\n" 
             << "Time: " + _time + "\n"
             << "Color: " + _color << endl;
    };
};

/*

int main() {
    Assignment a("CSE3150", "Homework 1", 3,
                 "10/25/2026", "11:59 PM");

    Quiz q("CSE3150", "Quiz 1", 2,
           "10/26/2026", "10:00 AM");

    Exam e("CSE3150", "Midterm", 5,
           "10/30/2026", "2:00 PM");

    Project p("CSE3150", "Final Project", 4,
              "11/15/2026", "11:59 PM");

    // Demonstrating polymorphism
    Task* tasks[] = {&a, &q, &e, &p};

    for (Task* task : tasks) {
        cout << task->print() << "\n" << endl;
    }

    return 0;
}

*/
