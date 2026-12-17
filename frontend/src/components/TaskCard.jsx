import { TASK_COLORS } from "../config/taskConfig";
import { formatTimeRange } from "../utils/dates";

// onEdit(task) is optional: when given, an Edit button shows in the top right corner
function TaskCard({ task, onEdit }) {
  return (
    <div
      style={{
        position: "relative",
        border: "1px solid black",
        padding: "10px",
        margin: "5px",
        backgroundColor: TASK_COLORS[task.type] || "white", // Default to white if type is not found
      }}
    >
      {onEdit && (
        <button
          onClick={() => onEdit(task)}
          title="Edit or delete this task"
          aria-label={`Edit ${task.name}`}
          style={{ position: "absolute", top: "6px", right: "6px" }}
        >
          ✎ Edit
        </button>
      )}

      <h3>{task.name}</h3>

      <p>Date: {task.date}</p>

      <p>Time: {formatTimeRange(task)}</p>

      <p>Type: {task.type}</p>

      <p>Difficulty: {task.difficulty}</p>
    </div>
  );
}

export default TaskCard;
