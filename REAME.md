# My person reference for working on the proejct #


### COMMAND LINE FOR TESTING ###
to view frontend:
    cd frontend
    npm run dev

see on...
    http://localhost:5173/




to run base c++ code only (seeing json outputs main is directly printing):
    g++ main.cpp course.cpp scheduler.cpp serializer.cpp task.cpp -o run
    ./run



moving from frontend to backend need to switch folders:
    /frontend -> /3150 Project 
        use "cd .."
    /3150 Project -> /frontend 
        use "cd frontend"



PS C:\Users\bdola\OneDrive\Desktop\3150 Project> g++ server.cpp -Ilibs/crow -IC:/msys64/ucrt64/include -o server -std=c++20 -lws2_32 -lmswsock
PS C:\Users\bdola\OneDrive\Desktop\3150 Project> ./server.exe
    ctrl + c to exit


new compile
g++ server.cpp data_loader.cpp task.cpp course.cpp serializer.cpp -Ilibs/crow -IC:/msys64/ucrt64/include -o server -std=c++20 -lws2_32 -lmswsock
.\server.exe

need 2 terminals for both the react 5173 and 18000800  one











last wokring compiler

g++ server.cpp data_loader.cpp serializer.cpp task.cpp course.cpp -Ilibs/crow -IC:/msys64/ucrt64/include -o server -std=c++20 -lws2_32 -lmswsock



Current command
g++ server.cpp data_loader.cpp serializer.cpp task.cpp course.cpp -Ilibs/crow -IC:/msys64/ucrt64/include -o server -std=c++20 -lws2_32 -lmswsock