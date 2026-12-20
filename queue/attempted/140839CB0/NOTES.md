
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:18:56

# 0x140839CB0 (uninitialised copy of 0x128-byte elements, with backout guard)

best.cpp is 4 bytes short. Shape is right: part copy ctors 0x2A5050 (+0x00) and 0x51EDB0 (+0xB8), then tail fields
double/int/int/bool at 0x110..0x120, backout guard destroying [last,last) via 0x705F70 at the end.
Still off: the original copies the 8-byte field at 0x110 with movsd (ours mov rax), keeps dest in rdi (push rdi) and
addresses dest through (dest - src) + src. Tried: member-wise copy, explicit CopyConstruct, tail struct with copy ctor,
double/float-pair wrapper with user copy ctor; none changed the register plan. A null-check-free placement new
(library form, noexcept) is needed.
