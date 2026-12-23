
## 2r-l35k (claude), 2026-12-23 22:26:24Z

## 2r-l35k, Dec 23
best.cpp: same instructions and size; built like the submitted sibling 0x14032C4B0 (same coordinate copies). Left:
two spill slots. The image spills nSize to [rsp+58h] and nX into tCoords.nX itself ([rsp+50h]; the taken branch
then reloads and stores it back), ours spills nX to [rsp+58h] and nSize to [rsp+5Ch], and so the drop record's
nX/nY copies come later in ours. Tried: non-const nX/nY, tCoords.nX assigned before the test, brace and ternary
assignments, field-wise else copy, inverted test, a DropSpace inline (as in 0x14032ED00) by pointer and by value,
and a 5-minute permuter walk (no gain).
