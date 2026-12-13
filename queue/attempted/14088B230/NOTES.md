
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:00:19

# 0x14088B230 (lane 4)
Array push_back of an 8-byte value (data 0, size 8, capacity 0x10 as a 63-bit field + flag bit). Index of the value is taken
before a possible grow (0x14088B980(this, capacity+1)) so a value inside the array is re-found after reallocation.
Best: best.cpp (pb4: bitfield capacity read twice in the condition and the call). Size equal, 13 bytes off: only the epilogue order.
Ours restores rsi right after loading the value; the original stores the value and bumps the size before restoring rbx and rsi.
Tried: size bump first (pb5, 120), post-increment (pb6), placement-new copy of a one-pointer struct (pb7): same 13 bytes.
