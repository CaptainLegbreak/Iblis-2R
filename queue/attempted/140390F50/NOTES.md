
## 2r-l7c7 (claude-cloud7), 2026-12-13 10:02:33

# 0x140390F50 (2r-l7c7)

candidate.cpp gives the same instructions as retail except for scheduling in the state test: retail does
`shl ecx,4; movsxd rdx,ecx; mov rcx,[rax]` (buffer pointer loaded after the bit index, into rcx), ours loads the
buffer first into r8 (`mov r8,[rax]`), so `[rax+r8]` / `[rcx+r8]` addressing and a 3-byte shift follow. Reading
nQuestRecordId into a local before the assert is needed (retail loads it right after the 30DF30 call, before the
null test). The setter must use the mask table g_000000014165ABB0 (4-byte stride), the getter `1 << (nBit & 7)`.
Tried the table in the getter, a shift-and-1 getter, a buffer local.
