import { useState } from "react";

function AddTaskView({ courses, loadCourses }) {
  const [taskType, setTaskType] = useState("assignment"); //A -> a
  const [taskName, setTaskName] = useState("");
  const [difficulty, setDifficulty] = useState(1);
  const [date, setDate] = useState("");
  const [time, setTime] = useState("");
  const {endTime, setEndTime} = useState("");
  const [course, setCourse] = useState("");
  const [newCourse, setNewCourse] = useState("");

  const handleSubmit = (e) => {
    e.preventDefault();

    if (endTime && endTime <= time) {
      alert("End time must be after start time");
      return;
    }

    const taskData = {
      type: taskType,
      name: taskName,
      difficulty: Number(difficulty),
      date,
      time,
      endTime,  // "" = calendar uses the default 1 hr block, otherwise use the user-specified end time
      courseName:
        course === "new-course"
          ? newCourse
          : course,
    };

    fetch("http://localhost:18080/addTask", {
      method: "POST",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify(taskData),
    })
      .then((response) => {
        if (!response.ok) {
          throw new Error(
            `HTTP error ${response.status}`
          );
        }
        return response.text();
      })
      .then((data) => {
        console.log(data);
        loadCourses(); // Refresh the courses list
        alert("Task submitted!");
      })
      .catch((error) => {
        console.error(error);
        alert("Error submitting task");
      });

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
            <option>assignment</option>
            <option>quiz</option>
            <option>exam</option>
            <option>project</option>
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
          <label>Start Time</label>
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
            <label> End Time (optional, default is 1 hour)</label>
            <br />
            <input
              type="time"
              value={endTime}
              onChange={(e) =>
                setEndTime(e.target.value)
              }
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