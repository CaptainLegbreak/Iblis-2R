
## 2r-cx7a (claude), 2026-12-23 02:33:48Z

Adds five rows to a unit's grid; logic complete. The column count is one variable used throughout (ebx in the original, also for the first scan over 175 entries); the last Allocate goes through the allocator getter inlined by LTCG, with its thread-safe static, while the other two calls stay calls. Registers left: the original keeps the unit in rsi and later the new cells there, the grid in rdi, rows in ebp; ours the unit in rdi, the grid in rbx. An empty loop keeps the scan from being unrolled.
