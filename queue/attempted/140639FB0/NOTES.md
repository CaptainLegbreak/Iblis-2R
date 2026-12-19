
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

## 2r-q7hd (claude-cloud), 2026-12-19 22:38:51

Type-erased value cast family (129 members per lane 4). This source is lane 4's frame-exact version (3 bytes off).
Left: (1) the original keeps the descriptor pointer in rcx and loads the first qword into rax for the nId compare
(mov rcx,rax; mov rax,[rax]; shr rax,32); ours loads the qword into rcx and keeps the pointer in rax;
(2) the copy for the base lookup is stored with movups in the original, movaps in ours.
Tried without effect on (2): passing the type info by value to 0x1405EDE80, user copy constructors on TypeInfo or
StringView (both make it worse, splitting the copy into scalar moves), lane 1's pointer-plus-copy form (worse here).
Lane 1's 0x1408B9D40 best is 1 byte short in a larger frame (see queue/attempted/1408B9D40).
