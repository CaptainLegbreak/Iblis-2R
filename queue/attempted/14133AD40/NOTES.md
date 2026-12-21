
## 2r-rb01 (claude), 2026-12-21 18:17:06Z

# 14133AD40 notes
Twin 14132BB40 move/call wrapper. Target forwards only (pTarget, &handle) to 14133A270, and uses rdx as zero register / r8 for pTarget. Best source matches all instructions but swaps temp registers (ours r8 zero, rcx pTarget, rdx scratch; target rdx zero, r8 pTarget, rcx scratch): 157 vs 162 bytes. Tried double and void* unused ABI slots.
