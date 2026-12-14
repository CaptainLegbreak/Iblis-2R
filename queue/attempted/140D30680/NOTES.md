
## 2r-8hy5 (claude), 2026-12-14 00:08:18

0x140D30680: everything matches except the three zero stores into the request record: the original stores immediates (mov qword/word/byte ptr [rsp+..], 0), ours goes through a zeroed eax (110 vs 115 bytes). Tried member stores, a constructor with an initialiser list and default member initialisers.
