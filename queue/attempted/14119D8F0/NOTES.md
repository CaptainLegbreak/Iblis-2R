
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:44:07

# Notes (2r-d6o7)
Protobuf serializer: field 2 (int at +0x20) via 0x140A6C720, field 3 (qword at +0x18) via 0x140713C40, then unknown fields via Metadata::Get (0x140A6CCA0).
`HasBit(int n) { return (nHasBits >> n) & 1; }` (as in 0x1411EEFA0) reproduces both tests: `test byte [rcx+0x10],1` and `shr eax,1; test al,1`. Writing through the pTarget parameter (no local) gets the same length (102).
Remaining difference is register choice only: the original moves the target into r8 once at entry and keeps it there (mov r8,rax after each call; mov rdx,r8 before the tail call; mov rax,r8 at the end). Ours keeps it in rdx and moves it to r8 before each call. Its first two instructions are also scheduled `test; mov r8,rdx; mov rbx,rcx` vs ours `test; mov rbx,rcx`.
The sibling 0x141175C40 has the same body but LTCG keeps `this` in r11 there.
