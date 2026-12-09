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

┌──────────────────────────────────────────────────────────────┐
│ Browser (TypeScript + Vite, port 5173)                       │
│ • Converter forms • Stopwatch/timer UI • Alarm list          │
└───────────────────────────────┬──────────────────────────────┘
│ REST + WebSocket (proxied by Vite)
▼
┌──────────────────────────────────────────────────────────────┐
│ Python API (FastAPI + uvicorn, port 8000)                    │
│ • /convert/* • /stopwatch/* • /timer/*                       │
│ • /clock • /alarm/* • /ws (500 ms tick)                      │
└───────────────────────────────┬──────────────────────────────┘
│ pybind11 extension module _core
▼
┌──────────────────────────────────────────────────────────────┐
│ C++ Core (shared library, compiled to _core.so / .pyd)       │
│ • Conversion tables • Stopwatch • CountdownTimer             │
│ • ISO-8601 time formatting                                   │
└──────────────────────────────────────────────────────────────┘



---

## Prerequisites

| Tool | Minimum version | Check with |
|---|---|---|
| **C++ compiler** | C++17 (GCC 9+, Clang 10+, MSVC 2019+) | `g++ --version` |
| **CMake** | 3.18+ | `cmake --version` |
| **Python** | 3.9+ | `python --version` |
| **Node.js** | 18+ | `node --version` |
| **npm** | 9+ | `npm --version` |

**Windows users:** install **Git Bash** or **WSL2** — the build commands assume a Unix shell.
See [Troubleshooting → Windows](#windows-cp-and-so-fail) for native PowerShell workarounds.

---

## Quick Start

Three terminals, in order. **Start from the repo root.**

### 1) Build the C++ core

```bash
cd core
pip install pybind11
cmake -B build -Dpybind11_DIR=$(python -m pybind11 --cmakedir)
cmake --build build
cp build/_core*.so ../server/          # Windows PowerShell: copy build\Release\_core*.pyd ..\server\
