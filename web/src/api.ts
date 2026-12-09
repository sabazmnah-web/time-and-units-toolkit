export const api = {
  convert: async (kind: string, value: number, frm: string, to: string) =>
    (await fetch(`/convert/${kind}`, {
      method: "POST",
      headers: { "content-type": "application/json" },
      body: JSON.stringify({ value, frm, to }),
    })).json() as Promise<{ result: number }>,

  newStopwatch: () => post<{ id: string }>("/stopwatch"),
  swOp: (id: string, op: "start"|"stop"|"reset") =>
    post<{ elapsed: number; running: boolean }>(`/stopwatch/${id}/${op}`),

  newTimer: (s: number) => post<{ id: string }>(`/timer?seconds=${s}`),
  timerOp: (id: string, op: "start"|"pause"|"reset", s?: number) =>
    post<{ remaining: number; running: boolean; expired: boolean }>(
      `/timer/${id}/${op}` + (s != null ? `?seconds=${s}` : "")),

  addAlarm: (when_iso: string, label = "") =>
    post<{ ok: boolean }>("/alarm", { when_iso, label }),
  listAlarms: () =>
    fetch("/alarm").then(r => r.json()) as Promise<
      { when: string; label: string; fired: boolean }[]>,
};

function post<T>(path: string, body?: unknown): Promise<T> {
  return fetch(path, {
    method: "POST",
    headers: body ? { "content-type": "application/json" } : {},
    body: body ? JSON.stringify(body) : undefined,
  }).then(r => r.json()) as Promise<T>;
}
