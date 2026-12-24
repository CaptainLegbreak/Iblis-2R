
## 2r-cl07 (claude), 2026-12-21 05:16:43Z

# 0x140C9B650 notes (2r-cl07)

Sets the flag at +0xB8 of the owner's target and, unless the third argument is set, records an undo entry
(0x18 bytes: vptr 0x1416AF6D8, owner, negated flag) at the front of the history queue at +0x60 through
0x14050FD00, then deletes entries from the back while more than ten remain.

candidate.cpp has the right body (262 of 266 bytes). What is left is the frame: the original keeps the bool in
esi (negated once before the allocation), the owner in rbx, the new entry in rdi, and saves r14 without ever using
it; the loop also reloads the size from memory on both paths. Tried: a constructor, an early `bool bUndo`, a queue
pointer local, Back()/PopBack() members and a reference to the back slot. None brought back the r14 save.
