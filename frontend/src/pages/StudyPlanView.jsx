import { useMemo, useState } from "react";
import { TASK_COLORS, WORK_CARD_COLOR } from "../config/taskConfig";
import { describeWorkDates, WORK_PATTERN_LABELS } from "../utils/workPlan";
import { formatTimeRange, todayString } from "../utils/dates";
import { updateTask } from "../api";

// Order of the cards. Add another function here (and a button) for more orderings.
const byDifficulty = (hardestFirst) => (a, b) =>
  (hardestFirst ? b.difficulty - a.difficulty : a.difficulty - b.difficulty) ||
  a.date.localeCompare(b.date) ||
  a.name.localeCompare(b.name);

function StudyCard({ task, busy, onSetPlanned }) {
  return (
    <div
      style={{
        border: "1px solid var(--border)",
        borderLeft: `8px solid ${TASK_COLORS[task.type] || "#888"}`,
        padding: "10px 14px",
        margin: "8px 5px",
        textAlign: "left",
      }}
    >
      <h3 style={{ margin: "0 0 6px" }}>
        {task.courseName}: {task.name}
      </h3>
      <div>
        {task.type} · Difficulty {task.difficulty}/10
      </div>
      <div>
        Due {task.date}, {formatTimeRange(task)}
      </div>
      <div>
        Work plan: {describeWorkDates(task)} ({task.buffer} day buffer, {WORK_PATTERN_LABELS[task.workPattern]})
      </div>

      <div style={{ marginTop: "8px" }}>
        {task.planned ? (
          <>
            <span
              style={{
                background: WORK_CARD_COLOR,
                color: "white",
                borderRadius: "4px",
                padding: "2px 8px",
                marginRight: "8px",
              }}
            >
              ✓ On calendar
            </span>
            <button disabled={busy} onClick={() => onSetPlanned(task, false)}>
              Remove work card
            </button>
          </>
        ) : (
          <>
            Add a work card to the calendar?{" "}
            <button disabled={busy} onClick={() => onSetPlanned(task, true)}>
              Yes, add it
            </button>
          </>
        )}
      </div>
    </div>
  );
}

function StudyPlanView({ courses, loadCourses }) {
  const [hardestFirst, setHardestFirst] = useState(true);
  const [includePast, setIncludePast] = useState(false);
  const [busyId, setBusyId] = useState(null);

  const tasks = useMemo(() => {
    const today = todayString();
    return courses
      .flatMap((course) => course.tasks)
      .filter((task) => includePast || task.date >= today)
      .sort(byDifficulty(hardestFirst));
  }, [courses, hardestFirst, includePast]);

  const setPlanned = (task, planned) => {
    setBusyId(task.id);
    updateTask(task.id, { planned })
      .then(loadCourses)
      .catch((error) => alert(`Could not update: ${error.message}`))
      .finally(() => setBusyId(null));
  };

  return (
    <div style={{ padding: "10px" }}>
      <h1>Study Plan</h1>

      <div style={{ marginBottom: "10px" }}>
        <button onClick={() => setHardestFirst((value) => !value)}>
          Order: {hardestFirst ? "hardest first" : "easiest first"}
        </button>{" "}
        <label>
          <input
            type="checkbox"
            checked={includePast}
            onChange={(e) => setIncludePast(e.target.checked)}
          />{" "}
          Include past due tasks
        </label>
      </div>

      {tasks.length === 0 && <p>No upcoming tasks to plan.</p>}

      {tasks.map((task) => (
        <StudyCard key={task.id} task={task} busy={busyId === task.id} onSetPlanned={setPlanned} />
      ))}
    </div>
  );
}

export default StudyPlanView;
