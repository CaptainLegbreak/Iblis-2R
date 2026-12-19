
## 2r-pty9 (claude), 2026-12-19 22:04:19

# Protobuf ByteSize with live registers across two middleware calls

candidate.cpp has the right field layout: two uint32 varints (0x18, 0x1C), a string (0x20, length at +8), a
uint64 varint at 0x28 sized by 0x140A6BCC0 (VarintSize64), a fixed32 at 0x30, then the unknown-field size via
0x140A6CFB0, cached at 0x14. The original keeps the has-bits in edx, the total in r8d and this in r9 across both
calls, which only LTCG's register allocation does (see docs/notes/claude.md, 2026-12-16, IPRA stubs). With plain
declarations the compiler uses rbx/rsi/rdi and a frame, 290 of 313 bytes. Same blocker as 0x1407408A0: it would
verify if a unit could define the two helpers as uncompared register-allocation stubs.
