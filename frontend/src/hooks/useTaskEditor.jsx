import { useState } from "react";
import TaskEditor from "../components/TaskEditor";

// Any page can offer "edit this task" with two lines:
//   const [openEditor, editor] = useTaskEditor(courses, loadCourses);
//   ...call openEditor(task) from a button, and put {editor} anywhere in the JSX
export function useTaskEditor(courses, loadCourses) {
  const [task, setTask] = useState(null);

  const editor = task && (
    <TaskEditor
      task={task}
      courses={courses}
      onClose={() => setTask(null)}
      onChanged={loadCourses}
    />
  );

  return [setTask, editor];
}
