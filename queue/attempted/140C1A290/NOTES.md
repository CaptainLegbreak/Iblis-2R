
## 2r-6yyw (claude), 2026-12-22 19:08:37Z

# 0x140C1A290 (2r-6yyw)

Copy assignment of a record: int, three Blizzard strings (assigned with 0x140069E00), four
optional 8-byte values (16 bytes each at +0x80..+0xB0) and a bool at +0xC0.

The optional assignment is not std::optional<long long> (that copies with movups): it
copies through a temporary, `*this = Optional(o)`, whose value slot is read even when
empty (the original's `mov rax, [rsp+0x20]`). candidate.cpp (the Optional template in
it, with the move-assign written `if (o.bHas && bHas) ... else if (o.bHas) ... else if
(bHas) bHas = false;`) is the same length with 18 bytes different: ours keeps the
temporary's value in a home slot ([rsp+0x30], frame 0x20, rbx saved in the rdx home slot)
while the original has a 0x30 frame with the temporary at [rsp+0x20] and rbx saved in
the r8 home slot.
Tried: union vs plain value member, an explicit named copy, alignas(16) on the optional,
std::optional over a type with user-defined copy (different code).
