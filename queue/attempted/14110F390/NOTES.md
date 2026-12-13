
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:18:02

# 0x14110F390

Make form, source is the whole bound: id, Message_1411765B0 (protobuf, InitSCC + memset has-bits), Value_14119D330 (vtbl CE390, 4 ptrs) at +0x30, Payload_14113D830 at +0x50.
Everything matches except a 6-byte scheduling diff at +0x60: ours computes the Assign argument (lea rdx,[rbx+0x30]) before the held value's vptr store, retail stores the vptr first.
Same blocker as 14110F5E0, 14110DA60, 1410F9C50, 1410F9D70. Tried: every zero order, volatile vptr, free-function Assign, local source pointer, int fields. Not solved.
