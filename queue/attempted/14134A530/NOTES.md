
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:11:26

# 0x14134A530 (lane 4)
Node free: drops the node's shared reference at +0x18 (uses, then weaks in the nWeaks-1==0 form), then tail-calls 0x140C0C2C0(&pThis->+0x30, pNode).
Best: best.cpp. Same size; only rsi and rdi are swapped (the original keeps pNode in rdi and the -1 in rsi).
Tried: open-coded release (nd1), shared_ptr-style member Decref/Decwref with an in-place destructor (nd2), a template destroy helper (nd3), allocator pointer taken first (nd4, worse).
