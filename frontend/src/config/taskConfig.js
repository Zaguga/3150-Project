// Single source of truth for task types and colors (used by cards, form, calendar, study plan).

// order here = order in the "Task Type" dropdown
export const TASK_TYPES = ["assignment", "quiz", "exam", "project"];

export const TASK_COLORS = {
  exam: "#e78585",
  quiz: "#894975",
  assignment: "#5754ab",
  project: "#7ad89d",
};

// work cards are always grey, whatever the task type is
export const WORK_CARD_COLOR = "#7d8590";
