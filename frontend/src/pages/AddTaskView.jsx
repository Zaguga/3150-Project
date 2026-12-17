import TaskForm from "../components/TaskForm";
import { addTask } from "../api";

function AddTaskView({ courses, loadCourses }) {
  const handleSubmit = (task) =>
    addTask(task)
      .then(() => {
        loadCourses(); // Refresh the courses list
        alert("Task submitted!");
      })
      .catch((error) => {
        console.error(error);
        alert(`Error submitting task: ${error.message}`);
      });

  return (
    <div style={{ padding: "20px" }}>
      <h1>Add Task</h1>

      <TaskForm courses={courses} submitLabel="Add Task" onSubmit={handleSubmit} />
    </div>
  );
}

export default AddTaskView;
