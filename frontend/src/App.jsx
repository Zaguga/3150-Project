import { useEffect, useState } from "react";
import CourseView from "./pages/CourseView";
import AddTaskView from "./pages/AddTaskView";

function App() {
  const [courses, setCourses] = useState([]);

  useEffect(() => {
    fetch("http://localhost:18080/courses")
      .then((response) => response.json())
      .then((data) => setCourses(data))
      .catch((error) => console.error(error));
  }, []);

  const [view, setView] = useState("courses");

  return (
  <div>
    <button
      onClick={() => setView("courses")}
    >
      Courses
    </button>

    <button
      onClick={() => setView("addTask")}
    >
      Add Task
    </button>

    {view === "courses" ? (
      <CourseView courses={courses} />
    ) : (
      <AddTaskView courses={courses} />
    )}
  </div>
);
}

export default App;