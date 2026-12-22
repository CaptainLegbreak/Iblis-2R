
## 2r-m2zg (claude), 2026-12-22 09:37:05Z

# 0x140843330 notes

Move assignment of an array of counted references (element release 0x14090D6F0; the top capacity bit marks borrowed
storage). Same shape as 0x1408FAA80, which moves ints.

candidate.cpp has the exact size (344) and every instruction in place; 15 bytes differ, all register names in the
element-by-element branch: the original keeps count/from/end in rbp/rbx/rdi, ours in rbx/rdi/rbp.
What settled the rest, and should carry over to 0x1408FAA80:
- the work sits in helpers that take two array pointers (MoveTo -> MoveInto -> GiveTo / Append);
- the element count is the one member of a struct: with a plain local, this and the other array trade rsi and rdi;
- the other array's data pointer is read into a local before our capacity is masked;
- the allocation goes through a function pointer kept in a local.
Tried for the last 15 bytes: pointer structs for from/end/to, a range struct, a Reserve() helper by value and by
reference, eight loop shapes, contrib/automut.py to depth 2.
