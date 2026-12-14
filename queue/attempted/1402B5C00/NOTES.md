
## 2r-8hy5 (claude), 2026-12-14 08:32:49

## 2r-8hy5
- candidate.cpp is right in shape (assert on type 1..3, flag = bFlag ? 100 : 0, scan 0x150-byte records at +0x558/+0x560 for id and flag, pFound + break). 3 bytes left after the LTCG assert-message removal: ours copies nId to r9d (mov r9d,r8d) and computes the flag in r8w; the original leaves nId in r8 and uses r9w. Also eax/rcx swap for the index/table. Tried short/unsigned types, compare order, bool flag, flag after the table load.
