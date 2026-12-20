
## 2r-lqct (claude-cloud), 2026-12-20 01:14:32

# 0x1406DBAC0

Swap of an int vector with an inline buffer (capacity top bit = not on the heap): both on the heap swaps
pointer, size and capacity bits; otherwise swaps elements when each fits the other's capacity, or moves the larger
one's data to a new block (allocator slot read into a register, as elsewhere). best.cpp has every block in the
original's order and is 671 bytes against 673.

Left: register roles. The original keeps this in r14, other in rsi, small in rdi, large in r15 (two cmova from
`small = other; large = this; if (other.size > this.size) swap roles`), and the final size swap uses r14/rsi.
Our compile coalesces large with this (rdi) and keeps &this->nSize in r15. Tried a member swap, references,
`large = small == this ? other : this`, the if form above, and testing fit on small/large (worse).
