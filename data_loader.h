#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <vector>
#include "course.h"

void loadData(std::vector<Course*>& courses);
void saveData(std::vector<Course*>& courses);   // rewrites data.txt from what is in memory

#endif
