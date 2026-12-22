
## 2r-8hy5 (claude), 2026-12-22 11:37:56Z

# 140F69430 (2r-8hy5)
A member returning a 0x18-byte view by value (rcx = this, rdx = return slot): take the shared text from virtual slot
0x58 (returns a ref-counted handle by value), copy it with sub_1407FCD00(ret, chars, len, len) (chars at +0x20 inline
when the int at +0x10 is >= 0, else the pointer at +0x18; len = that int & 0x3FFFFFFF), then the view = {copy (add-ref),
0, copy's length}; both handles released at the end (copy first). best.cpp: 270 vs 259.
What worked: returning the view by value from a member and passing the virtual's result straight into an inline copy
helper (the original uses rax from the virtual call, and both temporaries live to the end of the return statement).
Still off: the original reads the length twice (cmp [rcx+0x10],ebx / jge, then mov r8d,[rcx+0x10] after the branch)
and keeps the out pointer in rdi, zero in rbx and -1 in rsi with three pushes; ours loads the length once (test/jns)
and saves rbx in the home slot. Tried: if/ternary/assign forms of the text pointer, a 30-bit bitfield length, caching
the pointer in the release helper (277 B, worse).
