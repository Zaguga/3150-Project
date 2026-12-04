import { useEffect, useState } from "react";
import CourseView from "./pages/CourseView";
import AddTaskView from "./pages/AddTaskView";

function App() {
  const [courses, setCourses] = useState([]);

  const loadCourses = () => {
    fetch("http://localhost:18080/courses")
      .then((response) => response.json())
      .then((data) => setCourses(data))
      .catch((error) => console.error(error));
  };

  useEffect(() => {
    loadCourses();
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
      <AddTaskView courses={courses} loadCourses={loadCourses} />
    )}
  </div>
);
}

export default App;