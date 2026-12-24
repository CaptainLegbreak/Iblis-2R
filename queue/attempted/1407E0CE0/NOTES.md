
## 2r-pty9 (claude), 2026-12-21 17:34:35Z

Reserve for the global array of 0x110-byte elements (data 0x141D5CBE8, count ...EA0, capacity word ...EA8 with the
borrowed flag in bit 63). Grows to max(cap + cap/2, n), allocates from the registry under its lock, moves each
element (take pData, mark slot empty with 1, move the slot with 0x1407E2490), destroys the old range, frees the old
block unless borrowed, stores the new block and clears the borrowed bit.
Same length, logic complete. Two scheduling differences left: (1) retail copies the raw capacity word (mov rax,rcx)
before the cmp/cmovb of the new capacity, ours computes the xor afterwards from the new value; tried a bitfield
view, a captured raw copy (worse), operand swaps. (2) before the destroy call retail loads the count before the
data pointer; tried hoisted end, &data[count], locals, swapped add. Loop increment order (++pTo first) and the sign
test for the borrowed bit are already right in this source.
