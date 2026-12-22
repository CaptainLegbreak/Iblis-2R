
## 2r-9ydx (claude), 2026-12-22 09:04:44Z

# 0x00000001400FB1C0

Source is right but for one register: the shared zero is in rsi, the original has it in r15 (3 REX bytes, so 323 against 326).
What settled the rest: the dword at 0x0B is read before the assert; `#pragma function(memcpy)` makes the copy an ordinary
call, so the two coordinates are read again after it; the array is cleared with a memset of its own after the zero fields.
Tried without effect on r15: aggregate init, `= {}`, a named zero, chained zero assignments, field orders, the event
handler (0x1400CCE90) defined noinline in the unit, copy and clear written as loops.
