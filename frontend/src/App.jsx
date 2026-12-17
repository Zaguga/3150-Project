import { useEffect, useState } from "react";
import { getCourses } from "./api";
import CourseView from "./pages/CourseView";
import CalendarView from "./pages/CalendarView";
import StudyPlanView from "./pages/StudyPlanView";
import AddTaskView from "./pages/AddTaskView";

// To add a page: import it and add ONE line here. The buttons and the routing follow automatically.
// Every page receives { courses, loadCourses }.
const VIEWS = [
  { key: "courses", label: "Courses", Component: CourseView },
  { key: "calendar", label: "Calendar", Component: CalendarView },
  { key: "studyPlan", label: "Study Plan", Component: StudyPlanView },
  { key: "addTask", label: "Add Task", Component: AddTaskView },
];

function App() {
  const [courses, setCourses] = useState([]);
  const [view, setView] = useState(VIEWS[0].key);

  // returns the promise so a page can wait until the new data has arrived
  const loadCourses = () =>
    getCourses()
      .then(setCourses)
      .catch((error) => console.error(error));

  useEffect(() => {
    loadCourses();
  }, []);

  const ActiveView = VIEWS.find((v) => v.key === view).Component;

  return (
    <div>
      {VIEWS.map((v) => (
        <button key={v.key} onClick={() => setView(v.key)}>
          {v.label}
        </button>
      ))}

      <ActiveView courses={courses} loadCourses={loadCourses} />
    </div>
  );
}

export default App;
