
## 2r-cl07 (claude), 2026-12-21 05:26:50Z

# 0x140EF6700 notes (2r-cl07)

Another pool destructor of the family released by 2r-cl07 on Dec 21 (140EF64C0, 140EF65E0, 140EF6700, 140EF68C0,
140EF6B20, 140EF6CE0, 140EF6E00, 140EF7040, 140EF7200); see 140EF64C0's NOTES.md for the loop finding.

Layout: lock at +0x08, free count at +0x30, then an N-byte free list at +0x34, then the N items (8-aligned), whose
destructor is 140EDE2F0 (140EDE7B0 for 140EF65E0). candidate.cpp has the right size and instructions; 30 bytes
differ in register choice only (original: counter in esi, free count in edi). A lock-guard class for the count read
was tried too (31 bytes).
