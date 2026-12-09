import { api } from "./api";

const $ = <T extends HTMLElement>(id: string) => document.getElementById(id) as T;

/* ---- 1. Digital clock + 6. Alarm notifications via WebSocket ---- */
const clockEl = $("clock");
function connectWS() {
  const ws = new WebSocket(`ws://${location.host}/ws`);
  ws.onmessage = (ev) => {
    const data = JSON.parse(ev.data);
    clockEl.textContent = data.now.replace("T", " ");
    for (const a of data.firedAlarms ?? []) {
      // Browser notification + console beep
      if (Notification.permission === "granted")
        new Notification("Alarm", { body: a.label || a.when });
      console.log("ALARM:", a.label, a.when);
    }
  };
  ws.onclose = () => setTimeout(connectWS, 2000);
}
Notification.requestPermission().then(connectWS);

/* ---- 2. Temperature converter ---- */
$("tc-go").onclick = async () => {
  const v = Number(($("tc-val") as HTMLInputElement).value);
  const from = ($("tc-from") as HTMLSelectElement).value;
  const to   = ($("tc-to")   as HTMLSelectElement).value;
  const { result } = await api.convert("temperature", v, from, to);
  $("tc-out").textContent = `${result.toFixed(2)} °${to}`;
};

/* ---- 3. Unit converter ---- */
$("uc-go").onclick = async () => {
  const kind = ($("uc-kind") as HTMLSelectElement).value;
  const v    = Number(($("uc-val") as HTMLInputElement).value);
  const from = ($("uc-from") as HTMLInputElement).value.trim();
  const to   = ($("uc-to")   as HTMLInputElement).value.trim();
  const { result } = await api.convert(kind, v, from, to);
  $("uc-out").textContent = `${result} ${to}`;
};

/* ---- 4. Stopwatch ---- */
let swId = "";
async function ensureStopwatch() {
  if (!swId) swId = (await api.newStopwatch()).id;
  return swId;
}
$("sw-start").onclick = async () => await api.swOp(await ensureStopwatch(), "start");
$("sw-stop").onclick  = async () => await api.swOp(await ensureStopwatch(), "stop");
$("sw-reset").onclick = async () => { await api.swOp(await ensureStopwatch(), "reset"); $("sw-display").textContent = "0.000"; };

/* ---- 5. Countdown timer ---- */
let tiId = "";
let tiTotal = 30;
$("ti-start").onclick = async () => {
  if (!tiId) {
    tiTotal = Number(($("ti-secs") as HTMLInputElement).value);
    tiId = (await api.newTimer(tiTotal)).id;
  }
  await api.timerOp(tiId, "start");
};
$("ti-pause").onclick = async () => tiId && await api.timerOp(tiId, "pause");
$("ti-reset").onclick = async () => {
  if (!tiId) return;
  tiTotal = Number(($("ti-secs") as HTMLInputElement).value);
  await api.timerOp(tiId, "reset", tiTotal);
  $("ti-display").textContent = tiTotal.toFixed(1);
};

/* ---- Main render loop (updates stopwatch + timer + alarm list) ---- */
setInterval(async () => {
  if (swId) {
    const s = await (await fetch(`/stopwatch/${swId}`)).json();
    $("sw-display").textContent = s.elapsed.toFixed(3);
  }
  if (tiId) {
    const t = await (await fetch(`/timer/${tiId}`)).json();
    $("ti-display").textContent = t.expired ? "⏰ DONE" : t.remaining.toFixed(1);
  }
}, 100);

/* ---- 6. Alarm clock ---- */
$("al-add").onclick = async () => {
  const when = ($("al-when") as HTMLInputElement).value;
  const label = ($("al-label") as HTMLInputElement).value;
  if (!when) return;
  await api.addAlarm(when.length === 16 ? when + ":00" : when, label);
  renderAlarms();
};

async function renderAlarms() {
  const list = $("al-list");
  list.innerHTML = "";
  const alarms = await api.listAlarms();
  alarms.forEach((a) => {
    const li = document.createElement("li");
    li.textContent = `${a.when} — ${a.label}${a.fired ? " ✅" : ""}`;
    list.appendChild(li);
  });
}
renderAlarms();
