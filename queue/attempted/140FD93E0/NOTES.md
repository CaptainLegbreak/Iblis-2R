
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:46:48

# 0x140FD93E0

Fills a {pData, nCount, nStride} block from the source's reader (source vtable +0x08 returns the reader; reader vtable +0x38 takes the block by value and returns bool). If there is no reader or the read fails, the block is cleared with memset(pData, 0, max(nCount*nStride, 4)) using unsigned 32-bit arithmetic. nCount is read once, right after GetReader, and reused for both the copy and the size.

Logic settled (106 vs 109 bytes). Two shape differences remain: retail keeps pBlock in rbx and nCount in rdi (ours swaps them), and retail loads the slot into r8 and calls `call r8` after reading the vtable through rcx, where ours emits `call qword ptr [r8+0x38]`. Likely LTCG/PGO. 0x140FD99A0 is the same function with slot +0x40 instead of +0x38.
