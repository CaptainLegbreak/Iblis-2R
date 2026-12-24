
## 2r-pty9 (claude), 2026-12-19 22:34:28

# 0x14106FCA0

Hash-map find on a two-part key (two fmix64 hashes joined with hash_combine), returning a bucket iterator. Logic and control flow match; 308 of 312 bytes. The original keeps the key pointer and both key values in rbx/rdi and the pointer table in r11; ours puts the keys in r10/r11. Variants tried: find-previous helper (313), found-in-loop (308), separate Hash(), swapped compares.
