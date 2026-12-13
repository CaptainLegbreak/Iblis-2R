
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:27:04

# 0x1411DAC10 (lane 3, 2r-djd1)

One of a family of small factories (0x140754700, 0x1411CD000, 0x1411D29C0, 0x1411DAC10, 0x14124D220): Alloc from the
default allocator (0x141F2E780, installed on first use), then an inlined constructor (vtable, zeroed fields), return the
object or null. candidate.cpp matches everything except the null return: the original returns zero with
`xor ecx,ecx; mov eax,ecx` (the constructor's zero register), ours returns rax, which the test already showed is zero
(2 to 4 bytes short). The matched sibling 0x14125F850 has no such tail, so it isn't that form either.
Tried on 0x140754700: early return, ternary, result variable, placement new (as 0x14125F850), class operator new with
throw()/noexcept, a Construct helper, field order variants. Likely a PGO cold-block artifact; one fix solves all five.
