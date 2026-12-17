import Modal from "./Modal";
import TaskForm from "./TaskForm";
import { updateTask, deleteTask } from "../api";

// Pop-up to edit or delete one task. Used by the course cards and the calendar.
// onChanged() is called after a save/delete so the page can reload the courses.
function TaskEditor({ task, courses, onClose, onChanged }) {
  const finish = () => {
    onClose();
    return onChanged();
  };

  const save = (values) =>
    updateTask(task.id, values)
      .then(finish)
      .catch((error) => alert(`Could not save: ${error.message}`));

  const remove = () => {
    if (!window.confirm(`Delete "${task.name}"?`)) return;

    deleteTask(task.id)
      .then(finish)
      .catch((error) => alert(`Could not delete: ${error.message}`));
  };

  return (
    <Modal title="Edit Task" onClose={onClose}>
      <TaskForm courses={courses} initialValues={task} submitLabel="Save" onSubmit={save}>
        <button type="button" onClick={remove} style={{ marginLeft: "8px" }}>
          Delete
        </button>
        <button type="button" onClick={onClose} style={{ marginLeft: "8px" }}>
          Cancel
        </button>
      </TaskForm>
    </Modal>
  );
}

export default TaskEditor;
