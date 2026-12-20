
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 01:09:29

# 0x140538630

Move constructor: copies the head, moves two pointers at +8/+0x10 (the source's are reset to the empty value g_141658BC0), copies a 16-byte float block, an int and a byte, moves the optional payload (flag at +0xF8: int at +0x38, small array with 4 inline slots at +0x40, moved by 0x14053A380), then the small array with 10 inline slots at +0x100 (moved by 0x140539C80). best.cpp is 209 bytes with 7 bytes off.

What's left: the original loads the empty value into rax and the second pointer into r8. Ours does the reverse (r8 = empty value). Things that change it: the empty value in a local (needed, or it gets reloaded after each store), the float block as one 16-byte struct, and the small arrays initialised through inline Init members (so the stores are rcx-relative). Things that don't fix the swap: an exchange helper, a pair type with MoveFrom, a const declaration, other statement orders.
