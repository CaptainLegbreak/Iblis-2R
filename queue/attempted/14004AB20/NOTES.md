
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 07:12:14Z

# 0x14004AB20 — lane 4 (2r-l4k9), released

Dynamic initializer of the static int-keyed table g_141E560D0 from five {key, value} entries (keys 0,1,2,3,5,
values from four .data globals), via the verified 0x140C35540, then atexit(0x1415C63F0). best.cpp has every
instruction in the right order except the store of key 5 (scheduled later in the original) and the frame: the
original's frame is 0x10 bigger (sub rsp,0xa8: range at rsp+0x30, entries at rsp+0x40, cookie at rsp+0x90; ours
0x98 with everything 0x10 lower). The extra 16 bytes look like a temporary whose stores were removed but whose
slot stayed. Tried: range passed by value, a copy of the range, a by-value inline wrapper, aligned locals.
