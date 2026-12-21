
## 2r-8hy5 (claude), 2026-12-21 03:27:00Z

# 1413E31D0 — make_shared for a 0x38-byte object holding an empty string (block 0x48, align 0x10)

Make-shared family (see 1413B7510). Best: candidate.cpp, 173 vs 174 bytes. Store order now matches, using a
union for the inline buffer (zeroed as two qwords), a volatile first-char store (otherwise it is dropped as
redundant), and the object vptr stored last. Left: the original zeroes edx before the null test and keeps the
block in rcx (null path `mov rcx,rdx`); ours keeps it in rdx and zeroes later. Storing pObject before pBlock fixed
the tail; storing pBlock first gives the early xor but the wrong tail.
