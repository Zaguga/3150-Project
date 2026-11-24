#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "base.cpp"

using namespace std;

int main(){
    vector<Task*> tasks; // Vector to hold pointers to Task objects

    ifstream infile("data.txt");
    string line;
    
    while(getline(infile, line)){
        /*
        if(line.empty())
        {
            cout << "Empty line found, skipping..." << endl;
            continue;
        }
        */

        stringstream ss(line);

        string type;
        string course;
        string title;
        string difficultyStr;
        string date;
        string time; 

        getline(ss, type, ',');
        getline(ss, course, ',');
        getline(ss, title, ',');
        getline(ss, difficultyStr, ',');
        getline(ss, date, ',');
        getline(ss, time, ',');


        int difficulty = stoi(difficultyStr);

        if(type == "EXAM"){
            cout << "Creating Exam object..." << endl;
            tasks.push_back(new Exam(course, title, difficulty, date, time));
        }
        else if(type == "QUIZ"){
            cout << "Creating Quiz object..." << endl;
            tasks.push_back(new Quiz(course, title, difficulty, date, time));
        }
        else if(type == "PROJECT"){
            cout << "Creating Project object..." << endl;
            tasks.push_back(new Project(course, title, difficulty, date, time));
        }
        else if(type == "ASSIGNMENT"){
            cout << "Creating Assignment object..." << endl;
            tasks.push_back(new Assignment(course, title, difficulty, date, time));
        }
    }
    infile.close();

    for (Task* task : tasks) {
        task->print();
    }

    return 0;
}