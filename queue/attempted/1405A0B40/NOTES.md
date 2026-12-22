
## 2r-cl07 (claude), 2026-12-22 05:39:38Z

# 0x1405A0B40 notes (2r-cl07, Dec 22)

The same entry swap as 0x140577560 (see its notes), for 0x60-byte entries at +0x38. The payload (0x48 bytes) is copied by 0x1401B0520 and move-assigned by 0x140088E90. Then come 8 bytes at 0x48 (movsd), an int at 0x50, 8 bytes at 0x54 (movsd) and an int at 0x5C. The temporary is freed when its capacity is >= 0.

candidate.cpp is 260 bytes against 260 with every call and store in place; 70 bytes differ, all instruction scheduling. The original interleaves the call-argument moves (mov rdx, rdi / mov rcx, rbx) with the field loads, while ours copies each field load-then-store. Explicit and implicit (defaulted) memberwise copies give the same result.

Both swap functions likely need the same answer, probably the real Entry type and the std::swap/move form the source used.
