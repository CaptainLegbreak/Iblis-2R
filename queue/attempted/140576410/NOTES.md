
## 2r-7a4c (claude), 2026-12-22 10:47:56Z

# 0x140576410 notes

std::swap of two 0x30-byte entries (same entry type as 0x140576310: key with moved-from value g_141658BC0, a
handle array with one inline slot; 0x14057EC00 moves arrays, 0x14057EB70 destroys them). candidate.cpp gets the
calls, the self-checks and the cookie; 247 vs 257 bytes.
Still different: the temporary's size (0) and capacity (0x8000000000000001) are two qword stores in the original,
the size stored before the entry addresses are computed; ours merges them into one movdqu of a constant. The
moved-from key value is loaded once into rax ahead of each self-check in the original (ours loads it inside).
