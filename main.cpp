/*
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

#include "course.h"
#include "serializer.h"

using namespace std;

vector<Course*> _courses;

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




int main()
{
    ifstream infile("data.txt");
    string line;
    
    while(getline(infile, line)){
        if(line.empty())
        {
            cout << "Empty line found, skipping..." << endl;
            continue;
        }

        stringstream ss(line);

        string type;
        string courseName;
        string title;
        string difficultyStr;
        string date;
        string time; 

        getline(ss, type, ',');
        getline(ss, courseName, ',');
        getline(ss, title, ',');
        getline(ss, difficultyStr, ',');
        getline(ss, date, ',');
        getline(ss, time, ',');


        int difficulty = stoi(difficultyStr);



        Task* task = nullptr;


        if(type == "EXAM"){
            cout << "Creating Exam object..." << endl;
            task = new Exam(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else if(type == "QUIZ"){
            cout << "Creating Quiz object..." << endl;
            task = new Quiz(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else if(type == "PROJECT"){
            cout << "Creating Project object..." << endl;
            task = new Project(
                courseName,
                title,
                difficulty,
                date,
                time
            );
        }
        else if(type == "ASSIGNMENT"){
            cout << "Creating Assignment object..." << endl;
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
            cout << "Unknown task type: " << type << ", skipping..." << endl;
            continue;
        }

        Course* course = findCourse(_courses, courseName);
        if(course == nullptr)
        {
            course = new Course(courseName);
            _courses.push_back(course);
        }

        course->addTask(task);

    }

    infile.close();
/*
// testing 1st json task implementation
    for (Course* course : _courses)
    {
        for (Task* task : course->getTasks())
        {
            cout << taskToJson(task).dump(4) << endl; // 4 means pretty-print with 4 spaces
        }
    }

*/

/*
// testing 2nd json course implementation
    for (Course* course : _courses)
    {
        cout << courseToJson(course).dump(4) << endl;
    }
*/

/*
// testing 3rd json all courses implementation
    json allCourses = json::array();

    for (Course* course : _courses)
    {
        allCourses.push_back(courseToJson(course));
    }

    cout << allCourses.dump(4) << endl;


// making json info getting not main.cpp dependent, so instead of making array here then printing, make aray in serializer.cpp allgetter, and calling that function here, and printing its output.

    cout << getAllCoursesJson(_courses).dump(4) << endl;


}


*/