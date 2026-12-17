// Date helpers. Dates are "YYYY-MM-DD" strings and times are "HH:MM".
// Everything uses LOCAL dates on purpose: toISOString() converts to UTC and can shift a day.

export function parseDate(dateString) {
  const [year, month, day] = dateString.split("-").map(Number);
  return new Date(year, month - 1, day);
}

const pad = (n) => String(n).padStart(2, "0");

export function formatDate(date) {
  return `${date.getFullYear()}-${pad(date.getMonth() + 1)}-${pad(date.getDate())}`;
}

// addDays("2026-12-31", 1) -> "2027-01-01"   (negative numbers go back)
export function addDays(dateString, days) {
  const date = parseDate(dateString);
  date.setDate(date.getDate() + days);
  return formatDate(date);
}

export function todayString() {
  return formatDate(new Date());
}

// "09:00" or "09:00 - 11:30" when the task has an end time
export function formatTimeRange(task) {
  return task.endTime ? `${task.time} - ${task.endTime}` : task.time;
}
