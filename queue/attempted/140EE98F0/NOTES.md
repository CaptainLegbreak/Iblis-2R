
## 2r-8hpw (claude), 2026-12-20 01:01:18

# 0x140EE98F0

Teardown of an object: three owned parts at the first 8-byte boundary from +0x108 (Destroy(0) then free through the
hook at 0x141DE7278 or 0x1407E3030), a refcounted member at +0xE8 (slot 1 on the last reference), CloseHandle(+0xD8),
then free-and-null of +0xC0, +0xA8, +0x98, the array at +0x88 (0x140EECC50), +0x58, +0x40, +0x28, +0x18, +0x00.

candidate.cpp matches every instruction of the body. Only the register saves differ (the open home-slot family in
docs/MATCHING_LESSONS.md): the original stores rbx/rbp at [rsp+0x10]/[rsp+0x18] and pushes rsi, rdi, r14; ours stores
rbx/rbp/rsi/rdi at [rsp+8]..[rsp+0x20] and pushes r14 (16 bytes longer). Tried: a real destructor
(Object::~Object) instead of a free function, no change.
