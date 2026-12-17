import { TASK_COLORS, WORK_CARD_COLOR } from "../config/taskConfig";
import { getWorkDates } from "./workPlan";

// Each "event source" turns the courses JSON into FullCalendar events.
// To put something new on the calendar, write one more source and add it to EVENT_SOURCES.
// Every event carries extendedProps = { kind, task, ... } so clicks know what was clicked.

const allTasks = (courses) => courses.flatMap((course) => course.tasks);

// the real tasks, drawn as colored blocks at their start/end time
function taskEvents(courses) {
  return allTasks(courses).map((task) => {
    const start = new Date(`${task.date}T${task.time}`);
    const endOfDay = new Date(`${task.date}T23:59:59`);

    // use the task's end time if it has a valid one after the start,
    // otherwise default to a 1 hour block (never spilling past midnight)
    const hasEnd = /^\d{2}:\d{2}$/.test((task.endTime || "").trim());
    const customEnd = hasEnd ? new Date(`${task.date}T${task.endTime.trim()}`) : null;
    const end =
      customEnd && customEnd > start
        ? customEnd
        : new Date(Math.min(start.getTime() + 60 * 60000, endOfDay.getTime()));

    const color = TASK_COLORS[task.type] || "#888";
    return {
      id: `task-${task.id}`,
      title: `${task.courseName}: ${task.name}`,
      start,
      end,
      backgroundColor: color,
      borderColor: color,
      extendedProps: { kind: "task", task },
    };
  });
}

// the grey study/work cards: all-day events, so they sit at the very top of the day
function workCardEvents(courses) {
  return allTasks(courses)
    .filter((task) => task.planned)
    .flatMap((task) =>
      getWorkDates(task).map((workDate) => ({
        id: `work-${task.id}-${workDate}`,
        title: `Work: ${task.courseName}: ${task.name}`,
        start: workDate,
        allDay: true,
        backgroundColor: WORK_CARD_COLOR,
        borderColor: WORK_CARD_COLOR,
        extendedProps: { kind: "work", task, workDate },
      }))
    );
}

export const EVENT_SOURCES = [taskEvents, workCardEvents];

export const buildCalendarEvents = (courses, sources = EVENT_SOURCES) =>
  sources.flatMap((source) => source(courses));
