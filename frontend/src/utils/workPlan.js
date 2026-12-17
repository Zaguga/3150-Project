import { addDays } from "./dates";

// The NUMBER of days (task.buffer) is decided by Task::worktime() in the C++ backend (task.cpp).
// The LAYOUT of the work days is decided by task.workPattern, which each task type sets in the backend.
// Add a new pattern here (and return its name from Task::workPattern) to support a new layout.
export const WORK_PATTERNS = {
  // one work day, `buffer` days before the due date
  single: (dueDate, buffer) => [addDays(dueDate, -buffer)],

  // a work day on every day from `buffer` days before up until the due date
  daily: (dueDate, buffer) =>
    Array.from({ length: buffer }, (_, i) => addDays(dueDate, i - buffer)),
};

export const WORK_PATTERN_LABELS = {
  single: "one work day",
  daily: "every day until it is due",
};

// -> ["2026-12-16", "2026-12-17"]
export function getWorkDates(task) {
  const layout = WORK_PATTERNS[task.workPattern] || WORK_PATTERNS.daily;
  const buffer = Math.max(0, Number(task.buffer) || 0);
  return layout(task.date, buffer);
}

// "2026-12-16" or "2026-12-16 to 2026-12-17"
export function describeWorkDates(task) {
  const dates = getWorkDates(task);
  if (dates.length === 0) return "none";
  return dates.length === 1 ? dates[0] : `${dates[0]} to ${dates[dates.length - 1]}`;
}
