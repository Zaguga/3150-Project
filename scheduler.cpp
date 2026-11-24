#include "scheduler.h"

void Scheduler::printStudyRecommendations(vector<Course*>& courses)
{
    for(Course* course : courses)
    {
        vector<Task*> tasks = course->getTasks();

        for(Task* task : tasks)
        {
            cout << task->getName() << endl;
        }
    }
}