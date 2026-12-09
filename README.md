# time-and-units-toolkit

# ⏱️ ChronoKit

> A polyglot time & unit toolkit — **C++ `<chrono>` core**, **Python FastAPI server**, **TypeScript web UI**.

ChronoKit bundles six everyday utilities into one web application, built as a deliberate
three-language stack so each language does the job it's best at:

| Utility | What it does |
|---|---|
| 🌡️ **Temperature Converter** | Celsius ↔ Fahrenheit ↔ Kelvin |
| 📏 **Unit Converter** | Length, weight, area, and volume (multiple units each) |
| ⏲️ **Stopwatch** | High-precision elapsed-time tracking |
| ⏳ **Countdown Timer** | Set a duration, start/pause/reset, get an "expired" signal |
| 🕒 **Digital Clock** | Live wall clock, pushed via WebSocket |
| ⏰ **Alarm Clock** | Schedule alarms by ISO timestamp, receive browser notifications |

---

## Table of Contents

- [Why three languages?](#why-three-languages)
- [Architecture](#architecture)
- [Prerequisites](#prerequisites)
- [Quick Start](#quick-start)
- [Project Structure](#project-structure)
- [API Reference](#api-reference)
- [How It Works](#how-it-works)
- [Building from Scratch](#building-from-scratch)
- [Troubleshooting](#troubleshooting)
- [Roadmap](#roadmap)
- [License](#license)

---

## Why three languages?

Each layer owns exactly one concern — no duplication, no reinventing wheels:

| Layer | Language | Responsibility | Why |
|---|---|---|---|
| **Core** | C++17 + `<chrono>` | All math + timing primitives | `std::chrono::steady_clock` is **monotonic** — immune to NTP/wall-clock adjustments, so stopwatches stay accurate |
| **Server** | Python + FastAPI | State management, REST + WebSocket API | Fast to iterate; pybind11 exposes the C++ engine directly |
| **UI** | TypeScript + Vite | Browser rendering, user input | Type-safe, instant HMR, zero framework overhead |

**The bindings:** C++ → Python via **pybind11**. Python → TypeScript via **REST + WebSocket**.

---

## Architecture
