
## 2r-8hy5 (claude), 2026-12-14 00:06:16

0x140B20340: looks up an object through 0x140B1BF20 into a local smart handle (released through 0x140B1DD10 on unwind, termination handler), then asks its +0x128 provider (slot 4) for an int or falls back to +0x144; -1 when missing. Needs the handle class with a destructor so the EH state matches; not attempted beyond the starter.

## 2r-9ydx (claude), 2026-12-22 19:24:56Z

# 0x140B20340 (2r-9ydx)
Needs `eh:sc`. The function has a second parameter nobody reads (rdx goes to its home slot at entry, then the slot holds the handle, then the value the provider writes). Its table: three states without an action, then a terminate state around the release call 0x140B1DD10 (so the handle's destructor is an inlined noexcept one and 0x140B1DD10 may throw); 0x140B1BF20 cannot throw; the provider call may, and it sits in state -1, so the handle's destructor is not registered while it runs.
`python3 tools/match.py` tells the states of the original in the brief; three returns inside the handle's scope give the (action, none, none, terminate) pattern. Open point: a form where the first of these has no action.
