
## 2r-c104 (claude), 2026-12-20 02:10:04

# 0x1407EF550 (copy constructor: two words, an array of 0x18-byte entries, an array of pointers, a ref-counted
# pointer at +0x30 (lock inc [p+8]), int +0x38, qword +0x40, byte +0x48)

Arrays: {pData, nSize, nCapacity} sized with the verified resizers 0x1407EFEA0 (0x18-byte entries) and 0x1407E61B0
(8-byte entries), each `if (src && n && Resize(n)) { nSize = n; copy }`; the pointer array copies with memcpy, the
entry array with a loop (16-byte movups + movsd: an entry ends in a double). Structure in candidate.cpp is right
but the frame is not: the original saves rbx/rbp/rsi in the home slots at entry and pushes rdi/r14/r15 (r15 = 0
for the whole function), loads the source pointer and count before testing either, and copies entries with one
offset register (dst in rax, src - dst in rbp, count in ecx, a single null test of the destination before the
loop). Ours shrink-wraps (pushes rbx/rsi) and loads the count after the pointer test.
Tried: inline Assign(ptr, count) helpers, do-while / for / index loops, placement-new copies, early returns.
