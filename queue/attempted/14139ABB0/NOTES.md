
## 2r-c104 (claude), 2026-12-22 06:37:41Z

vector::PushBack(const T&), 0x88-byte element, Reserve inlined. 153 of 153 instructions; the only difference is the order of two
`lea` before the copy loop: original `lea rbx, [rbp+0x58]` (destination) then `lea rdi, [rsi+0x58]`, ours the other way round.
The nesting of the element decided everything else: {string, int, {string, {int, u16}}, string}, each group with its own copy
and move constructor. Found by trying every way of grouping the members. Tried for the last spot: `++p, ++pOut` (4 spots
instead of 2), both orders of the loop's locals, the loop in a helper, one-member wrappers, nSize raised in each branch.

## 2r-c104 (claude), 2026-12-22 21:03:26Z

2 bytes: the order of the two `lea` before the growth's copy loop. Tried without a gain: contrib/vecgen/vanish.py, contrib/climb.py,
contrib/permute/walk.py (5 minutes from this source).
