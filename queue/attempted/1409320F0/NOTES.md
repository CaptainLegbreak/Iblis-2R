
## 2r-38pl (claude-cloud), 2026-12-14 15:41:21

# 1409320F0 lessons
- Box union: min of the two min corners (minss this, other), max of the two max corners, each written back as movsd (x,y) plus a dword (z via a stack spill).
- The original carries a /GS cookie with the z spill at [rsp+8] and the cookie at [rsp+0x10]. None of these drew a cookie: by-value Vector returns from inline helpers (float[3] array), a Vector with constructors, out-pointer helpers into named locals, a one-element Vector array local. The instruction body is otherwise close (scheduling of the min loads differs).
- Next idea: find which local type draws a cookie for a 12-byte float vector (maybe a class with a char-typed member or an array of 1- or 2-byte elements), or a temporary whose address is passed to a non-inline call.
