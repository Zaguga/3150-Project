import { useMemo, useState } from "react";
import FullCalendar from "@fullcalendar/react";
import dayGridPlugin from "@fullcalendar/daygrid";
import timeGridPlugin from "@fullcalendar/timegrid";
import multiMonthPlugin from "@fullcalendar/multimonth";
import interactionPlugin from "@fullcalendar/interaction";

// same colors as TaskCard.jsx
const taskColors = {
  exam: "#e78585",
  quiz: "#894975",
  assignment: "#5754ab",
  project: "#7ad89d",
};

// Turn the courses -> tasks JSON from /courses into FullCalendar events.
// Backend dates are "YYYY-MM-DD" and times are "HH:MM" (24h).
function toEvents(courses) {
  return courses.flatMap((course) =>
    course.tasks.map((task) => {
      const start = new Date(`${task.date}T${task.time}`);
      // show each task as a 45 min block, but never spill past midnight
      const endOfDay = new Date(`${task.date}T23:59:59`);
      //use the task's end time if it has a valid one after the start,
      // otherwise default to a 1 hour block (never spilling past midnight)
      const hasEnd = /^\d{2}:\d{2}$/.test((task.endTime || "").trim());
      const customEnd = hasEnd ? new Date(`${task.date}T${task.endTime.trim()}`) : null;
      const end = 
        customEnd && customEnd > start
          ? customEnd
          : new Date(Math.min(start.getTime() + 60 * 60000, endOfDay.getTime()));
      const color = taskColors[task.type] || "#888";
      return {
        id: `${course.name}|${task.name}|${task.date}|${task.time}`,
        title: `${course.name}: ${task.name}`,
        start,
        end,
        backgroundColor: color,
        borderColor: color,
        extendedProps: task,
      };
    })
  );
}

function CalendarView({ courses }) {
  const [selected, setSelected] = useState(null);
  const events = useMemo(() => toEvents(courses), [courses]);

  return (
    <div style={{ padding: "10px", textAlign: "left" }}>
      {/* legend */}
      <div style={{ display: "flex", gap: "14px", marginBottom: "8px" }}>
        {Object.entries(taskColors).map(([type, color]) => (
          <span key={type}>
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
            {type}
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
        eventClick={(info) => setSelected(info.event.extendedProps)}
      />

      {selected && (
        <div style={{ border: "1px solid black", padding: "10px", marginTop: "10px" }}>
          <button onClick={() => setSelected(null)} style={{ float: "right" }}>
            ✕
          </button>
          <h3>{selected.name}</h3>
          <p>Course: {selected.courseName}</p>
          <p>Type: {selected.type}</p>
          <p>
            When : {selected.date}, {selected.time}
            {selected.endTime ? ` - ${selected.endTime}` : ""}
          </p>
          <p>Difficulty: {selected.difficulty}</p>
        </div>
      )}
    </div>
  );
}

export default CalendarView;
