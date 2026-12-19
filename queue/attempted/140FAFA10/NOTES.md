
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:39:25

## 2r-l7c7, 2026-12-19
Detach of a {owner, registry} handle: lazily numbered type id (global lock 0x141EBB1C0, counter 0x141DEA0C8),
registry lookup under the registry's own lock via an inline Find with a scoped lock guard (that guard is what
gives the separate lea rcx,[rbp+8] before each LeaveCriticalSection), entry vfunc +0x30(registry, id, owner),
then the shared-owner release through the free hook (same as 0x140614050) and both fields cleared.
candidate.cpp matches except the prologue's save slots: the original leaves rcx's home slot free and saves
rbp/r14/r15 at [rsp+0x48]/[rsp+0x50]/[rsp+0x58], ours uses [rsp+0x40]/[rsp+0x48]/[rsp+0x50] (6 bytes), plus the
rdi/rbx swap that follows from it. Same symptom as 0x140933480. Tried: id by reference, release as an inline member,
a by-reference lambda, taking &pThis. Twins: 0x140FA82B0 / 0x140FAFA10 (only the type-id global differs).
