
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:12:30Z

# 0x14013F6E0 (map value for a name, looked up upper-cased)

candidate.cpp: key string built from "" then assigned, toupper loop with its end computed once, hash/find with the
approved 0x140069FB0 arg-0 drop, key in an inner scope so the null test comes after its destructor. 5 bytes long:
(1) the image reuses the key's data pointer (rbx, read before the find call) in the destructor's free, ours rereads it
after find (we pass &key to find, so it may have changed: LTCG knew find leaves it alone); (2) the loop end is
`lea rdi,[rdx+rbx]` in the image, `[rbx+rdx]` here whatever the operand order in the source.
