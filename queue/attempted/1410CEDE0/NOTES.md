
## 2r-8hy5 (claude), 2026-12-14 03:47:18

# 0x1410CEDE0 release notes

Register allocation only. A local two-double record (plain struct, so it draws the /GS cookie)
is initialized element by element with sub_1403264A0, then filled from the two pointers and
copied to the out pointer (movsd/unpcklpd/movups) and returned. Frame, cookie and copy are equal.
The only difference is the loop registers: the original keeps the pointer in rdi and the count
in rbx; ours swaps them. Tried: a Value class with that constructor (array construct), an
index loop, a count-down index, a pointer loop with a for and with a do/while.
