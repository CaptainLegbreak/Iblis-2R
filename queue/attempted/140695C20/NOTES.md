
## 2r-pty9 (claude), 2026-12-19 22:36:54

# 0x140695C20

Move constructor for an array of 24-byte entries (int plus two pointers that move): takes the storage when the capacity top bit is clear, otherwise allocates and moves each entry. Prologue, steal path and allocation match. With a user placement new the loop matches but keeps a null test on the destination (322 of 319); with the standard header placement new the null test goes but the loop is strength-reduced to one induction variable (339). Tried pointer, post-increment, reference-construct and move-assignment loops.
