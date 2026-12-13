
## 2r-8hy5 (claude), 2026-12-13 23:23:21

At-exit destructor of a global inline string (data g_0000000141D27578, capacity g_0000000141D27588, negative while inline). candidate.cpp
gives every instruction of the original, but MSVC 14.28 with these flags also leaves a dead 5-byte
`mov rbx, [rsp+0x20]` block after the tail jump (63 bytes against 58). Tried: an inline Free helper, a
destructor, reading the pointer after the allocator call (45 bytes), an early return, and a sign-bit mask.
Same family as 0x1415DB410, 0x1415DB450, 0x1415DB490, 0x1415DB4D0, 0x1415DB510, 0x1415DB550.
