import { useState } from "react";
import { TASK_TYPES } from "../config/taskConfig";

// The ONE task form. "Add Task" and the "Edit Task" pop-up both use it.
// To add a field to tasks: add it to EMPTY_TASK and add one <Field> below.

const NEW_COURSE = "new-course";

const EMPTY_TASK = {
  type: TASK_TYPES[0],
  name: "",
  difficulty: 1,
  date: "",
  time: "",
  endTime: "",
  courseName: "",
};

// keep only the form's fields (a task from the server also has id, buffer, ...)
const pickFields = (source) =>
  Object.fromEntries(
    Object.keys(EMPTY_TASK).map((key) => [key, source[key] ?? EMPTY_TASK[key]])
  );

function Field({ label, children }) {
  return (
    <div>
      <label>{label}</label>
      <br />
      {children}
      <br />
      <br />
    </div>
  );
}

// onSubmit(task) gets { type, name, difficulty, date, time, endTime, courseName }
// `children` are extra buttons shown next to the submit button (Delete, Cancel, ...)
function TaskForm({ courses, initialValues = EMPTY_TASK, submitLabel = "Save", onSubmit, children }) {
  const [values, setValues] = useState(() => pickFields(initialValues));
  const [newCourse, setNewCourse] = useState("");
  const isNewCourse = values.courseName === NEW_COURSE;

  // props for a controlled input: value + onChange
  const bind = (field) => ({
    value: values[field],
    onChange: (e) => setValues((current) => ({ ...current, [field]: e.target.value })),
  });

  const handleSubmit = (e) => {
    e.preventDefault();

    if (values.endTime && values.endTime <= values.time) {
      alert("End time must be after start time");
      return;
    }

    onSubmit({
      ...values,
      difficulty: Number(values.difficulty),
      courseName: isNewCourse ? newCourse.trim() : values.courseName,
    });
  };

  return (
    <form onSubmit={handleSubmit}>
      <Field label="Task Type">
        <select {...bind("type")}>
          {TASK_TYPES.map((type) => (
            <option key={type}>{type}</option>
          ))}
        </select>
      </Field>

      <Field label="Task Name">
        <input type="text" {...bind("name")} placeholder="Enter task name" required />
      </Field>

      <Field label="Difficulty (1-10)">
        <input type="number" min="1" max="10" {...bind("difficulty")} required />
      </Field>

      <Field label="Date">
        <input type="date" {...bind("date")} required />
      </Field>

      <Field label="Start Time">
        <input type="time" {...bind("time")} required />
      </Field>

      <Field label="End Time (optional, default is 1 hour)">
        <input type="time" {...bind("endTime")} />
      </Field>

      <Field label="Course">
        <select {...bind("courseName")} required>
          <option value="">Select Course</option>
          {courses.map((course) => (
            <option key={course.name} value={course.name}>
              {course.name}
            </option>
          ))}
          <option value={NEW_COURSE}>+ Create New Course</option>
        </select>
      </Field>

      {isNewCourse && (
        <Field label="New Course Name">
          <input
            type="text"
            value={newCourse}
            onChange={(e) => setNewCourse(e.target.value)}
            required
          />
        </Field>
      )}

      <button type="submit">{submitLabel}</button>
      {children}
    </form>
  );
}

export default TaskForm;
