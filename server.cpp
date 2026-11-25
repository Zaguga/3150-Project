#include "crow/app.h"
#include "crow/middlewares/cors.h"

#include "course.h"
#include "serializer.h"
#include "data_loader.h"

#include <iostream>
#include <fstream>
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

    CROW_ROUTE(app, "/addTask")
    .methods("POST"_method)
    ([&courses](const crow::request& req)
    {
        auto body = nlohmann::json::parse(req.body);

        std::string type = body["type"];
        std::string name = body["name"];
        int difficulty = body["difficulty"];
        std::string date = body["date"];
        std::string time = body["time"];
        std::string courseName = body["courseName"];

        std::ofstream file("data.txt", std::ios::app);

        file
            << type << ","
            << courseName << ","
            << name << ","
            << difficulty << ","
            << date << ","
            << time << ","
            << std::endl;

        return crow::response(200, "Task saved");
    });

    app.port(18080).run();

    return 0;
}


