
## 2r-38pl (claude-cloud), 2026-12-14 18:57:21

Shares the inlined static slot table with 140157DD0 (guard 141F8A110, atexit thunk 1415B0A60). Body matches after tools/pgo.py's
layout except for loop-head padding: pgo.py pads the slot loop head to 16 after moving the initialiser inline, but the original
loop head (+0x66) is unpadded (PGO cold loop?). Ours 160 bytes vs 150. Best source: inline GetSlotTable() static + pointer loop.
