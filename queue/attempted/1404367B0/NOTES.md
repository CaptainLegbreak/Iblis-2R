
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:40:17Z

# 0x1404367B0 (lane 4)

Still 187 vs 188. Moving the type check before the list load fixes the order of the checks; what is left is that ours moves the manager to rdi right after the frame and reuses it for pList, while the original keeps the manager in rcx and loads the type into eax. Tried: switch in the body with default return, nesting everything under one if, one combined condition, a 64-bit slot local. None changed the register choice.
