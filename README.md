# time-and-units-toolkit

> A polyglot time & unit toolkit — C++ `<chrono>` core, Python FastAPI server, TypeScript web UI.

Six utilities in one app: **temperature converter**, **unit converter** (length, weight, area, volume), **stopwatch**, **countdown timer**, **digital clock**, and **alarm clock** — all powered by a single compiled C++ engine and driven from the browser.

---

## ✨ Features

| Tool | Description |
|---|---|
| 🌡️ **Temperature Converter** | Convert between Celsius, Fahrenheit, and Kelvin |
| 📏 **Unit Converter** | Length, weight, area, and volume conversions (SI + imperial) |
| ⏱️ **Stopwatch** | High-precision elapsed-time measurement via `std::chrono::steady_clock` |
| ⏳ **Countdown Timer** | Set a duration, pause, resume, reset, and get notified when it expires |
| 🕒 **Digital Clock** | Live current date/time pushed over WebSocket |
| ⏰ **Alarm Clock** | Schedule alarms; browser notifications fire when the time arrives |

---

## 🏗️ Architecture

```mermaid
graph TD
    UI["TypeScript Web UI<br/>(Vite, browser)"]
    API["Python FastAPI<br/>localhost:8000"]
    Core["C++ &lt;chrono&gt; core<br/>(compiled .so)"]

    UI <-->|REST + WebSocket| API
    API <-->|pybind11| Core
```

Three languages, each doing what it's best at:

| Layer | Language | Responsibility |
|---|---|---|
| **Core** | C++17 + `<chrono>` | All conversion math, monotonic timing, ISO time |
| **Server** | Python 3.11+ / FastAPI | Instance management, REST endpoints, WebSocket push |
| **UI** | TypeScript / Vite | Rendering, input, live updates |

No logic is duplicated across languages — the C++ core is the single source of truth for math and timing.

---

## 📁 Project structure

```text
chronokit/
├── core/                     # C++ engine (pybind11 module)
│   ├── include/core.hpp
│   ├── src/core.cpp
│   ├── src/bindings.cpp
│   └── CMakeLists.txt
├── server/                   # Python FastAPI backend
│   ├── app/main.py
│   ├── _core*.so             # ← compiled from core/ during build
│   └── requirements.txt
└── web/                      # TypeScript frontend
    ├── index.html
    ├── src/api.ts
    ├── src/main.ts
    ├── package.json
    └── vite.config.ts
```

---

## 🚀 Quick start

### Prerequisites

| Tool | Version |
|---|---|
| C++ compiler | C++17-capable (GCC 9+, Clang 10+, MSVC 2019+) |
| CMake | 3.18+ |
| Python | 3.9+ |
| Node.js | 18+ |
| npm | 9+ |

**Windows users:** use **Git Bash** or **WSL**. The build commands use Unix paths (`cp`, `$(...)`, `.so`).

### Install & run

Run each block from the **project root** in a terminal. Blocks 1–2 finish and return to the prompt. Block 3 runs a long-lived server — start it in a **second terminal**.

```bash
# 1) Build the C++ core and expose it as a Python extension module
cd core
pip install pybind11
cmake -B build -Dpybind11_DIR=$(python -m pybind11 --cmakedir)
cmake --build build
cp build/_core*.so ../server/

# 2) Install Python deps and start the API (Terminal 1)
cd ../server
pip install -r requirements.txt
uvicorn app.main:app --reload --port 8000

# 3) Install frontend deps and start the UI (Terminal 2)
cd ../web
npm install
npm run dev
```

Then open:

- **UI** → http://localhost:5173
- **API docs** → http://localhost:8000/docs
- **WebSocket** → `ws://localhost:8000/ws`

Stop each server with `Ctrl+C`.

---

## 🔌 API reference

### Conversion

| Method | Endpoint | Body | Returns |
|---|---|---|---|
| `POST` | `/convert/temperature` | `{ "value": 100, "frm": "C", "to": "F" }` | `{ "result": 212.0 }` |
| `POST` | `/convert/length` | `{ "value": 1, "frm": "m", "to": "ft" }` | `{ "result": 3.2808 }` |
| `POST` | `/convert/weight` | `{ "value": 1, "frm": "kg", "to": "lb" }` | `{ "result": 2.2046 }` |
| `POST` | `/convert/area` | `{ "value": 1, "frm": "ha", "to": "ac" }` | `{ "result": 2.4711 }` |
| `POST` | `/convert/volume` | `{ "value": 1, "frm": "l", "to": "gal" }` | `{ "result": 0.2642 }` |

**Supported units**

- **Temperature:** `C`, `F`, `K`
- **Length:** `m`, `km`, `cm`, `mm`, `in`, `ft`, `yd`, `mi`
- **Weight:** `g`, `kg`, `mg`, `t`, `oz`, `lb`
- **Area:** `m2`, `km2`, `cm2`, `ha`, `ft2`, `ac`
- **Volume:** `l`, `ml`, `m3`, `gal`, `qt`, `cup`

### Stopwatch

| Method | Endpoint | Description |
|---|---|---|
| `POST` | `/stopwatch` | Create a new stopwatch → `{ "id": "..." }` |
| `POST` | `/stopwatch/{id}/start` | Start / resume |
| `POST` | `/stopwatch/{id}/stop` | Stop |
| `POST` | `/stopwatch/{id}/reset` | Reset to zero |
| `GET`  | `/stopwatch/{id}` | Read `{ elapsed, running }` |

### Countdown timer

| Method | Endpoint | Description |
|---|---|---|
| `POST` | `/timer?seconds=30` | Create a timer → `{ "id": "..." }` |
| `POST` | `/timer/{id}/start` | Start / resume |
| `POST` | `/timer/{id}/pause` | Pause |
| `POST` | `/timer/{id}/reset?seconds=30` | Reset with new duration |
| `GET`  | `/timer/{id}` | Read `{ remaining, running, expired }` |

### Clock & alarms

| Method | Endpoint | Description |
|---|---|---|
| `GET`    | `/clock` | Current time → `{ "now": "2026-12-09T14:30:00" }` |
| `POST`   | `/alarm` | Add alarm — body `{ "when_iso": "2026-12-09T15:00:00", "label": "standup" }` |
| `GET`    | `/alarm` | List all alarms |
| `DELETE` | `/alarm/{idx}` | Remove by index |
| `WS`     | `/ws` | Live tick + `firedAlarms` events every 500 ms |

---

## 🧠 Design notes

### Why `steady_clock` for stopwatch/timer?

`std::chrono::system_clock` tracks wall time and can jump backward or forward on NTP sync — which would corrupt a running stopwatch. `steady_clock` is **monotonic** and never goes backward, so elapsed time is always accurate.

The **digital clock** and **alarm clock**, by contrast, use `system_clock` (via `now_iso8601()`), because they need to match the user's wall-clock time, not a monotonic counter.

### Why pybind11?

It's header-only at the consumer side, produces a single `.so` / `.pyd`, integrates cleanly with CMake, and keeps the bindings surface tiny. No SWIG, no ctypes, no `extern "C"` glue.

### Why WebSocket for the clock?

Polling `/clock` every 500 ms from every open tab hammers the API. A single WebSocket per tab receives clock ticks **and** alarm-fire events in the same message — one connection, two features, no duplicated scheduling.

### Why one C++ core, not three conversions?

If the length-to-feet factor lives in C++, Python, and TypeScript, they *will* drift. Here the factor table exists exactly once — in `core/src/core.cpp` — and both other layers just call it.

---

## 🧪 Testing (optional next step)

Suggested layout:

```text
core/tests/          # Catch2 or GoogleTest
server/tests/        # pytest + httpx
web/tests/           # vitest
```

Example pytest:

```python
import _core

def test_temp_c_to_f():
    assert _core.convert_temperature(100, "C", "F") == 212.0

def test_stopwatch_elapsed():
    sw = _core.Stopwatch()
    sw.start()
    import time; time.sleep(0.1)
    sw.stop()
    assert 0.09 < sw.elapsed_seconds() < 0.2
```

---

## 🛠️ Windows build notes

If you must use native PowerShell/CMD instead of Git Bash/WSL:

```powershell
cd core
pip install pybind11
python -m pybind11 --cmakedir        # copy the printed path
cmake -B build -Dpybind11_DIR="C:\copied\path\here"
cmake --build build --config Release
copy build\Release\_core*.pyd ..\server\
```

The extension becomes `.pyd` instead of `.so`.

---

## 🗺️ Roadmap

- [ ] Persist stopwatches, timers, and alarms in SQLite so restarts don't wipe them
- [ ] Auth + per-user isolation for multi-user deployments
- [ ] Custom unit registration at runtime
- [ ] Timezone-aware alarms
- [ ] PWA install + offline converter mode
- [ ] Docker Compose one-liner

---

## 📄 License

MIT — do what you like, attribution appreciated.

---

## 🙏 Credits

Built as a demonstration of three-tier polyglot architecture: **C++17** for correctness-critical timing, **Python 3.11 / FastAPI** for orchestration, **TypeScript** for the interface. Each layer stays in its lane.
