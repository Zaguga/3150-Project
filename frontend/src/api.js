// Every call to the C++ server lives here. Change the address or add an endpoint in this one file.

const API_URL = "http://localhost:18080";

async function request(path, options = {}) {
  const response = await fetch(`${API_URL}${path}`, {
    ...options,
    // only send a JSON header when there is a body (keeps plain GETs simple for CORS)
    headers: options.body ? { "Content-Type": "application/json" } : {},
  });

  if (!response.ok) {
    const message = await response.text().catch(() => "");
    throw new Error(message || `HTTP error ${response.status}`);
  }

  return response;
}

export const getCourses = () => request("/courses").then((r) => r.json());

export const addTask = (task) =>
  request("/addTask", { method: "POST", body: JSON.stringify(task) });

// `changes` can be the whole edit form or just the fields that changed, e.g. { planned: true }
export const updateTask = (id, changes) =>
  request(`/tasks/${id}`, { method: "PATCH", body: JSON.stringify(changes) });

export const deleteTask = (id) => request(`/tasks/${id}`, { method: "DELETE" });
