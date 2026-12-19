
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:06:13

# 0x140639FB0 notes (lane 2r-l4k9)

A type-erased value cast: compares the held type's id with the descriptor from sub_140629EA0, asks the
manager (op 8 for type info, op 5 for the data pointer), or goes through the base link that sub_1405EDE80
finds and tail-calls its cast function.
best.cpp is 217 bytes against 219, with the same shape. What's left:
- the original keeps the descriptor pointer in rcx (mov rcx, rax) and does the id compare on rax; ours swaps them;
- the original zeroes the held type info with movups and copies into it unaligned (movups); ours uses movdqu and movaps.
Tried: a reference vs a copy of the wanted type, a default constructor vs a three-argument one, copying inside
the finder, a named descriptor pointer.
