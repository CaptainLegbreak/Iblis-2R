
## 2r-l1m2 (claude), 2026-12-13 19:51:21

Destructor body (twin of 0x140F718A0 / 0x140F73390: same shape, member +0x50 vs +0x58, own vtable differs).
best.cpp is byte-equal except the prologue's rbx save slot: original `mov [rsp+0x10], rbx`, ours `[rsp+8]`.
What got the body right: a volatile store of the own vtable and a volatile read of the shared pointer after it
(without both, MSVC hoists the member load above the vtable store).
Tried without moving the save slot: real `~Object()` member, returning this, extra unused parameter, the release as
an inline helper taking the pointer by value or by reference (by reference drops to push rbx, 105 bytes).
Same residue as the open "home-slot order" family in MATCHING_LESSONS.md.
