
## 2r-q7hd (claude-cloud), 2026-12-19 23:21:15

ForEach over a blob's linked records (first at blob+0x14, end at blob+0x18, next at record+0x18) with a callable
passed by value (inline or tagged heap object; destroyed at the end with Destroy(0) and sub_14005EF70).
Got: the tagged callable as a union with a one-bit field (gives test byte ptr [rdi],1), a copy of the record pointer
as the call's argument. Left (9 bytes): the original keeps that argument in its frame at [rsp+0x20] (frame 0x30, so
no free home slot, as if four register parameters) and has a zero in rbp for a cmove in the next-record step; ours
puts the argument in a home slot (frame 0x20) and has no rbp.
