// serializer.h -- json conversion functions for Course and Task objects

#ifndef SERIALIZER_H
#define SERIALIZER_H

#include "task.h"
#include "json.hpp"
#include "course.h"

#include <vector>

using json = nlohmann::json;

json taskToJson(Task* task);
json courseToJson(Course* course);
json allCoursesToJson(vector<Course*>& courses);
json getAllCoursesJson(vector<Course*>& courses);


#endif // SERIALIZER_H