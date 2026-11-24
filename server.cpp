#include "crow/app.h"

#include "course.h"
#include "serializer.h"
#include "data_loader.h"

#include <vector>

using namespace std;

int main()
{
    vector<Course*> courses;

    loadData(courses);

    crow::SimpleApp app;

    CROW_ROUTE(app, "/")
    ([]()
    {
        return "Server is running!";
    });

    CROW_ROUTE(app, "/courses")
    ([&courses]()
    {
        return getAllCoursesJson(courses).dump(4);
    });

    app.port(18080).run();

    return 0;
}


