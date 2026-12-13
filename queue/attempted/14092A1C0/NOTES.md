
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:43:16

Null-checked reset/construct of {Entry[4] (16 B, init by 0x1403264A0), float 1.0 at +0x40, six pointers at +0x48..+0x70}.
Only register choice differs (23 bytes): original keeps pThis in rsi, the walking pointer in rbx and the count in rdi;
ours keeps pThis in rbx, the pointer in rdi, the count in rsi. Tried unsigned/int/u64 index, pointer loop, range-for,
do-while, an inline helper, placement new with Entry/Object constructors: all give ours (the pointer loops give 100 B).
