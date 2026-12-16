const taskColors = {
    exam: '#e78585',
    quiz: '#894975',
    assignment: '#5754ab',
    project: '#7ad89d',
}



function TaskCard({ task }) {
  return (
    <div
      style={{
        border: "1px solid black",
        padding: "10px",
        margin: "5px",
        backgroundColor: taskColors[task.type] || 'white', // Default to white if type is not found
      }}
    >
      <h3>{task.name}</h3>

      <p>Date: {task.date}</p>

      <p>Time: {task.time}{task.endTime ? ` - ${task.endTime}` : ""}</p>

      <p>Type: {task.type}</p>

      <p>Difficulty: {task.difficulty}</p>
    </div>
  );
}

export default TaskCard;