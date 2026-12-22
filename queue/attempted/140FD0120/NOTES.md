
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:50:34Z

# 0x140FD0120 — tag five 16-byte values with kinds and pass them on

Logic in candidate.cpp: copies five {u64, u32, u32} values (first by rcx, rest by r8, r9 and two stack args) into
local {value, int kind} records with kinds 0x22, 0x21, 0x21, 0x1F, 0x19, then calls 0x140FCDAC0(target from rdx,
nullptr, &first, ..., &fifth). Blockers: the original sets up an rbp frame (`lea rbp,[rsp-0x47]`) with no stack
cookie and copies each value field by field; ours uses an rsp frame, adds a /GS cookie and copies with movups.
