
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:44:16

# 0x1411D4CB0 notes (lane 2r-l4k9)

Protobuf factory: allocate 0x50 bytes (alignment 0x10) from the default allocator and construct a message with a string
at 0x20, pointers at 0x18 and 0x28, a repeated field at 0x30 (zeroed before the 0x140713320 call) and a value at 0x48.
best.cpp has the same instructions except register use after the call: the original loads the shared empty string into
rax, stores the has-bits qword, stores the string, then sets rax to the result; ours loads into rcx and sets rax
earlier. Tried six orders of the body stores and an early null return.
