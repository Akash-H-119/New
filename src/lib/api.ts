// src/lib/api.ts

// Use same-origin API calls.
// Nginx will proxy /api → backend:4000 inside Kubernetes
const getApiUrl = () => "";

const getWsUrl = () => {
  // WebSocket should also use same-origin
  if (window.location.protocol === "https:") {
    return `wss://${window.location.host}`;
  }
  return `ws://${window.location.host}`;
};

export const API_URL = getApiUrl();
export const WS_URL = getWsUrl();

export async function apiFetch(
  path: string,
  options: RequestInit = {}
) {
  const res = await fetch(`${API_URL}${path}`, {
    headers: {
      "Content-Type": "application/json",
      ...(options.headers || {}),
    },
    ...options,
  });

  if (!res.ok) {
    let message = "API request failed";
    try {
      const data = await res.json();
      message = data.error || message;
    } catch {
      // ignore JSON parse error
    }
    throw new Error(message);
  }

  return res.json();
}
