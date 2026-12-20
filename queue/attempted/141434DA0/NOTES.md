
## 2r-uct3 (claude), 2026-12-20 00:21:18

# 0x141434DA0 open-addressed table find (double hashing)

Best source in candidate.cpp: 255 bytes against 249. Logic and control flow match: hash masked to 31 bits, start
index (hash ^ 1<<26) % size, step 1 + hash % (size-1), 24-byte slots, equality callback at +0x10, size at +0x34
reread after the call, 0x80000001 marks an empty slot, other negative hashes are deleted slots remembered as the
first free one.

What is left is register allocation: the original keeps the key in rbx and spills the slot array pointer to the
home slot of rcx ([rsp+0x60]); ours keeps the slot array in r13 and spills the key to its home slot, which turns
`lea r14,[r8+rcx*8]` into `lea reg,[rcx*8]; add reg,r13` and adds the rdx home store. Tried: loop as for/do-while,
reading size first, const pointers, const void* key, reference to the slot, folding the hash checks, reading the
slots through the table at the end (that one gives the tail shape of the original). None moved the spill choice.
