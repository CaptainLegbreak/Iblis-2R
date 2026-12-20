
## 2r-pty9 (claude), 2026-12-20 00:32:41

Ray from the camera position along its rotated forward axis (sub_1400D4D60 with the vector at
0x14165BD90) meets the plane y = 0; returns the override point at 0x10C when the flag at 0x118 is
set, and the vector at 0x14165BDB0 when the ray points up (denominator >= 0).

Best source (candidate.cpp): array-based Vec3 with loop operators, which brings the /GS cookie
and the same frame. It can't match: the original keeps the return pointer in r9 across the call
to sub_1400D4D60 (whole-program register knowledge about that callee), while a normal build must
save it in a callee-saved register (push rbx). Same family as the protobuf ByteSize functions that
keep a value in r8 across a call. Skip-list candidate.
