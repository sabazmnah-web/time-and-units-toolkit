from __future__ import annotations
import asyncio, uuid
from typing import Optional
from fastapi import FastAPI, HTTPException, WebSocket, WebSocketDisconnect
from pydantic import BaseModel
import _core

app = FastAPI()

class ConvReq(BaseModel):
    value: float
    frm: str
    to: str

def _conv(fn):
    def handler(r: ConvReq):
        return {"result": fn(r.value, r.frm, r.to)}
    return handler

for kind in ["temperature", "length", "weight", "area", "volume"]:
    app.post(f"/convert/{kind}")(_conv(getattr(_core, f"convert_{kind}")))

stopwatches: dict[str, _core.Stopwatch] = {}

@app.post("/stopwatch")
def new_stopwatch():
    sid = str(uuid.uuid4())
    stopwatches[sid] = _core.Stopwatch()
    return {"id": sid}

@app.post("/stopwatch/{sid}/{op}")
def sw_op(sid: str, op: str):
    sw = stopwatches.get(sid)
    if not sw: raise HTTPException(404)
    if   op == "start": sw.start()
    elif op == "stop":  sw.stop()
    elif op == "reset": sw.reset()
    else: raise HTTPException(400)
    return {"elapsed": sw.elapsed_seconds(), "running": sw.running()}

@app.get("/stopwatch/{sid}")
def sw_get(sid: str):
    sw = stopwatches.get(sid)
    if not sw: raise HTTPException(404)
    return {"elapsed": sw.elapsed_seconds(), "running": sw.running()}

timers: dict[str, _core.CountdownTimer] = {}

@app.post("/timer")
def new_timer(seconds: float):
    tid = str(uuid.uuid4())
    timers[tid] = _core.CountdownTimer(seconds)
    return {"id": tid}

@app.post("/timer/{tid}/{op}")
def t_op(tid: str, op: str, seconds: Optional[float] = None):
    t = timers.get(tid)
    if not t: raise HTTPException(404)
    if   op == "start": t.start()
    elif op == "pause": t.pause()
    elif op == "reset": t.reset(seconds or 0)
    else: raise HTTPException(400)
    return {"remaining": t.remaining_seconds(),
            "running":   t.running(),
            "expired":   t.expired()}

@app.get("/timer/{tid}")
def t_get(tid: str):
    t = timers.get(tid)
    if not t: raise HTTPException(404)
    return {"remaining": t.remaining_seconds(),
            "running":   t.running(),
            "expired":   t.expired()}

@app.get("/clock")
def clock():
    return {"now": _core.now_iso8601()}

alarms: list[dict] = []

class AlarmReq(BaseModel):
    when_iso: str
    label: str = ""

@app.post("/alarm")
def add_alarm(r: AlarmReq):
    alarms.append({"when": r.when_iso, "label": r.label, "fired": False})
    return {"ok": True, "count": len(alarms)}

@app.get("/alarm")
def list_alarms():
    return alarms

@app.delete("/alarm/{idx}")
def del_alarm(idx: int):
    if 0 <= idx < len(alarms):
        alarms.pop(idx)
    return {"ok": True}

@app.websocket("/ws")
async def ws(websocket: WebSocket):
    await websocket.accept()
    try:
        while True:
            now = _core.now_iso8601()
            fired = []
            for a in alarms:
                if not a["fired"] and now >= a["when"]:
                    a["fired"] = True
                    fired.append(a)
            await websocket.send_json({"now": now, "firedAlarms": fired})
            await asyncio.sleep(0.5)
    except WebSocketDisconnect:
        pass
