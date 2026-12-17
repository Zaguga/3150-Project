import TaskCard from "../components/TaskCard";
import { useTaskEditor } from "../hooks/useTaskEditor";

function CourseView({ courses, loadCourses }) {
  const [openEditor, editor] = useTaskEditor(courses, loadCourses);

  return (
    <div>
      <h1>Course Scheduler</h1>

      {courses.map((course) => (
        <div key={course.name}>
          <h2>{course.name}</h2>

          {course.tasks.map((task) => (
            <TaskCard key={task.id} task={task} onEdit={openEditor} />
          ))}
        </div>
      ))}

      {editor}
    </div>
  );
}

export default CourseView;
