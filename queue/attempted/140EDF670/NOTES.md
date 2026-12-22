
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:23:43Z

# 0x140EDF670 — one merge step of a merge sort job (8-byte records keyed by their first u32)

Logic is in candidate.cpp: buffers at (this+0xF1) rounded up to 8, two 16-byte buffer entries chosen by pass
parity; job fields at +0x70 pass, +0x74 start, +0x7C left count, +0x80 right count. The run ends use 32-bit byte
counts (`shl esi,3`, `lea ebp,[rdx*8]`), which candidate.cpp reproduces. Merge body (cmov pointer select, copy,
branch to advance) matches. Remaining: the original keeps the values in rbx/rbp/rsi/rdi (4 saves) and places the
left-copy tail loop inside the merge loop's fall-through, sharing one epilogue; ours uses fewer registers and
puts that loop after its own ret. Tried the early-exit form and the classic `while (l<le && r<re)` form.
