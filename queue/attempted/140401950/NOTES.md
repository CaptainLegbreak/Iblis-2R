
## 2r-c104 (claude), 2026-12-23 00:34:47Z

Three small differences once the dropped arguments of 0x14036AF70 (0, 6 and 7) are out: `add ecx,-5` for the y (ours `sub ecx,5`; the x is `add` in both), the spawn's
+0x2C stored before the game rather than after, and rbp restored after `and [rax+50h]` rather than before. Same registers, frame and everything else.
Tried: += -5, - 5, a helper that moves the point, y first, a separate source point, values for the dropped arguments, walk.py 100 s.
