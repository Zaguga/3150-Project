import { useMemo, useState } from "react";
import FullCalendar from "@fullcalendar/react";
import dayGridPlugin from "@fullcalendar/daygrid";
import timeGridPlugin from "@fullcalendar/timegrid";
import multiMonthPlugin from "@fullcalendar/multimonth";
import interactionPlugin from "@fullcalendar/interaction";

import { TASK_COLORS, WORK_CARD_COLOR } from "../config/taskConfig";
import { buildCalendarEvents } from "../utils/calendarEvents";
import { WORK_PATTERN_LABELS } from "../utils/workPlan";
import { formatTimeRange } from "../utils/dates";
import { updateTask } from "../api";
import { useTaskEditor } from "../hooks/useTaskEditor";

const LEGEND = { ...TASK_COLORS, "work plan": WORK_CARD_COLOR };

// How an event looks inside the calendar. Real tasks keep FullCalendar's default look.
// Work cards show everything: course, name, due time, due date and difficulty.
function renderEventContent(arg) {
  const { kind, task } = arg.event.extendedProps;
  if (kind !== "work") return true; // true = default rendering

  // the year view cells are tiny, so keep it to one line there
  if (arg.view.type === "multiMonthYear") {
    return <span>{`${task.courseName}: ${task.name}`}</span>;
  }

  return (
    <div style={{ whiteSpace: "normal", lineHeight: 1.25, padding: "1px 3px", fontSize: "0.85em" }}>
      <div style={{ fontWeight: "bold" }}>
        {task.courseName}: {task.name}
      </div>
      <div>
        Due {task.date} {formatTimeRange(task)} · Difficulty {task.difficulty}
      </div>
    </div>
  );
}

// the box that opens under the calendar when an event is clicked
function EventDetails({ selected, onClose, onEdit, onRemoveWorkCard }) {
  const { kind, task, workDate } = selected;
  const isWork = kind === "work";

  return (
    <div style={{ border: "1px solid black", padding: "10px", marginTop: "10px" }}>
      <button onClick={onClose} style={{ float: "right" }}>
        ✕
      </button>
      <h3>{isWork ? `Work session: ${task.name}` : task.name}</h3>
      <p>Course: {task.courseName}</p>
      <p>Type: {task.type}</p>
      <p>
        {isWork ? "Due" : "When"}: {task.date}, {formatTimeRange(task)}
      </p>
      <p>Difficulty: {task.difficulty}</p>
      {isWork && (
        <p>
          Work day: {workDate} ({task.buffer} day buffer, {WORK_PATTERN_LABELS[task.workPattern]})
        </p>
      )}

      <button onClick={() => onEdit(task)}>{isWork ? "Edit task" : "Edit"}</button>
      {isWork && (
        <button onClick={() => onRemoveWorkCard(task)} style={{ marginLeft: "8px" }}>
          Remove from calendar
        </button>
      )}
    </div>
  );
}

function CalendarView({ courses, loadCourses }) {
  const [selected, setSelected] = useState(null); // { kind, task, workDate? }
  const [openEditor, editor] = useTaskEditor(courses, loadCourses);
  const events = useMemo(() => buildCalendarEvents(courses), [courses]);

  const removeWorkCard = (task) =>
    updateTask(task.id, { planned: false })
      .then(() => {
        setSelected(null);
        return loadCourses();
      })
      .catch((error) => alert(`Could not update: ${error.message}`));

  const edit = (task) => {
    setSelected(null);
    openEditor(task);
  };

  return (
    <div style={{ padding: "10px", textAlign: "left" }}>
      {/* legend */}
      <div style={{ display: "flex", gap: "14px", marginBottom: "8px" }}>
        {Object.entries(LEGEND).map(([label, color]) => (
          <span key={label}>
            <span
              style={{
                display: "inline-block",
                width: 12,
                height: 12,
                background: color,
                marginRight: 4,
                borderRadius: 2,
              }}
            />
            {label}
          </span>
        ))}
      </div>

      <FullCalendar
        plugins={[dayGridPlugin, timeGridPlugin, multiMonthPlugin, interactionPlugin]}
        initialView="dayGridMonth"
        headerToolbar={{
          left: "prev,next today",
          center: "title",
          right: "multiMonthYear,dayGridMonth,timeGridWeek,timeGridDay",
        }}
        buttonText={{
          today: "Today",
          multiMonthYear: "Year",
          dayGridMonth: "Month",
          timeGridWeek: "Week",
          timeGridDay: "Day",
        }}
        navLinks={true}        // click a date/month title to jump into that view
        eventDisplay="block"   // colored rectangles instead of dots
        scrollTime="08:00:00"
        height="auto"
        events={events}
        eventContent={renderEventContent}
        eventClick={(info) => setSelected(info.event.extendedProps)}
      />

      {selected && (
        <EventDetails
          selected={selected}
          onClose={() => setSelected(null)}
          onEdit={edit}
          onRemoveWorkCard={removeWorkCard}
        />
      )}

      {editor}
    </div>
  );
}

export default CalendarView;
