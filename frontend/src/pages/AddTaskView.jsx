import { useState } from "react";

function AddTaskView({ courses }) {
  const [taskType, setTaskType] = useState("Assignment");
  const [taskName, setTaskName] = useState("");
  const [difficulty, setDifficulty] = useState(1);
  const [date, setDate] = useState("");
  const [time, setTime] = useState("");
  const [course, setCourse] = useState("");
  const [newCourse, setNewCourse] = useState("");

  const handleSubmit = (e) => {
    e.preventDefault();

    const taskData = {
      type: taskType,
      name: taskName,
      difficulty: Number(difficulty),
      date,
      time,
      courseName:
        course === "new-course"
          ? newCourse
          : course,
    };

    console.log(taskData);

    alert("Task submitted! Check the console.");
  };

  return (
    <div style={{ padding: "20px" }}>
      <h1>Add Task</h1>

      <form onSubmit={handleSubmit}>
        <div>
          <label>Task Type</label>
          <br />
          <select
            value={taskType}
            onChange={(e) =>
              setTaskType(e.target.value)
            }
          >
            <option>Assignment</option>
            <option>Quiz</option>
            <option>Exam</option>
            <option>Project</option>
          </select>
        </div>

        <br />

        <div>
          <label>Task Name</label>
          <br />
          <input
            type="text"
            value={taskName}
            onChange={(e) =>
              setTaskName(e.target.value)
            }
            placeholder="Enter task name"
            required
          />
        </div>

        <br />

        <div>
          <label>Difficulty (1-10)</label>
          <br />
          <input
            type="number"
            min="1"
            max="10"
            value={difficulty}
            onChange={(e) =>
              setDifficulty(e.target.value)
            }
            required
          />
        </div>

        <br />

        <div>
          <label>Date</label>
          <br />
          <input
            type="date"
            value={date}
            onChange={(e) =>
              setDate(e.target.value)
            }
            required
          />
        </div>

        <br />

        <div>
          <label>Time</label>
          <br />
          <input
            type="time"
            value={time}
            onChange={(e) =>
              setTime(e.target.value)
            }
            required
          />
        </div>

        <br />

        <div>
          <label>Course</label>
          <br />
          <select
            value={course}
            onChange={(e) =>
              setCourse(e.target.value)
            }
            required
          >
            <option value="">
              Select Course
            </option>

            {courses.map((course) => (
              <option
                key={course.name}
                value={course.name}
              >
                {course.name}
              </option>
            ))}

            <option value="new-course">
              + Create New Course
            </option>
          </select>
        </div>

        {course === "new-course" && (
          <>
            <br />

            <div>
              <label>New Course Name</label>
              <br />
              <input
                type="text"
                value={newCourse}
                onChange={(e) =>
                  setNewCourse(e.target.value)
                }
                required
              />
            </div>
          </>
        )}

        <br />

        <button type="submit">
          Add Task
        </button>
      </form>
    </div>
  );
}

export default AddTaskView;