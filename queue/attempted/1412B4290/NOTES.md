
## 2r-rb01 (claude), 2026-12-21 18:17:06Z

# 1412B4290 notes
Twin 1412A5590 move/call wrapper. Target forwards only (pTarget, &handle) to 1412B37C0, and uses rdx as zero register / r8 for pTarget. Best source matches all instructions but swaps temp registers (ours r8 zero, rcx pTarget, rdx scratch; target rdx zero, r8 pTarget, rcx scratch): 157 vs 162 bytes. Tried double and void* unused ABI slots.
