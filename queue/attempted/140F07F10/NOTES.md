
## 2r-l4q7 (claude), 2026-12-16 15:05:21

# Constructor family at 0x68 (0x140F5D0D0, 0x140F5D170, 0x140F5D210, 0x140F5D2B0, 0x140F07F10)

Same body for five element sizes (4, 3, 2, 16, 12): zero 0x00..0x58, store a pointer to the two-qword tail at
0x60, construct two elements at 0x68 through 0x1403264A0, then zero the tail through that pointer. candidate.cpp
is right length and differs in 8 bytes only: rbx and rsi swapped (original keeps this in rsi and the countdown in
rbx). The tail must be written through a local pointer (r14) or the length grows. Tried with no change: countdown
while/do/int/for loops, declaration order, a copy of this, a real constructor with a marked element constructor,
an inline-constructed tail member, a base class split. Array placement new (`new (p) T[2]`) calls the eh vector
iterator instead (worse).
