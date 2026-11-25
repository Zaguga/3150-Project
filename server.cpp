#include "crow/app.h"
#include "crow/middlewares/cors.h"

#include "course.h"
#include "serializer.h"
#include "data_loader.h"

#include <vector>

using namespace std;

int main()
{
    vector<Course*> courses;

    loadData(courses);

    //crow::SimpleApp app;
    crow::App<crow::CORSHandler> app;
    auto& cors = app.get_middleware<crow::CORSHandler>();
    cors.global()
        .origin("http://localhost:5173")
        .methods("GET"_method, "POST"_method)
        .headers("Content-Type");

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


