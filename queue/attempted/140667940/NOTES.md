
## 2r-gg31 (claude), 2026-12-12 23:48:10

Recursive rect getter: when the node inherits, it asks its parent and returns
{origin 0, parent width, parent height}; otherwise it returns its own 16-byte rect at +0x70.
candidate.cpp has the right shape and is 2 bytes long: the original zeroes the origin with
`xor eax, eax; mov [rbx], rax` before copying the two ints, while every form tried
(aggregate, ctor, field stores, copy then clear, two-int origin, size substruct) stores
the zero as an immediate after the copies, or copies through the stack.
