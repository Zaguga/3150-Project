import TaskCard from "../components/TaskCard";

function CourseView({ courses }) {
  return (
    <div>
      <h1>Course Scheduler</h1>

      {courses.map((course) => (
        <div key={course.name}>
          <h2>{course.name}</h2>

          {course.tasks.map((task) => (
            <TaskCard
              key={`${course.name}-${task.name}`}
              task={task}
            />
          ))}
        </div>
      ))}
    </div>
  );
}

export default CourseView;