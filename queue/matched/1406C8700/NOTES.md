# 0x1406C8700
Protobuf New() (same family as 14121EF40): 0x30 bytes, vtable 174DAD8, metadata 0, sub_1406A3620, qword 0 at +0x10,
two empty-string pointers (g_141CFBD30) at 0x18/0x20, qword 0 at +0x28.
candidate.cpp (nHasBits = 0 right after the call) is the closest: the original loads the empty-string pointer and does
mov rax, rbx before the +0x10 store; ours stores first. Ctor-body order sinks the store below the strings; an init-list
store lands before the call. Store scheduling.
