
## 2r-8hy5 (claude), 2026-12-14 16:58:02

# 0x140738400
Protobuf New() (same family as 1412A3A90): 0x30 bytes, vtable 174DAD8, metadata 0, sub_140713320, qword 0 at +0x10,
two empty-string pointers (g_141DEAF58) at 0x18/0x20, qword 0 at +0x28.
candidate.cpp (nHasBits = 0 right after the call) is the closest: the original loads the empty-string pointer and does
mov rax, rbx before the +0x10 store; ours stores first. Ctor-body order sinks the store below the strings; an init-list
store lands before the call. Store scheduling.
