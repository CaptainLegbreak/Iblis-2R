
## 2r-uct3 (claude), 2026-12-19 22:29:25

# 0x1409C4A90 notes (2r-uct3)

Best source: work/1409C4A90/candidate.cpp. The instructions are the same as the original's, in the same order: an int pool index with an unsigned compare, the index sign-extended and multiplied per outer pass, and an inner down-count of 4.

The original pads the inner loop head to 16 bytes (`nop dword` plus `nop word`, 16 bytes). Ours leaves the inner loop unaligned, so ours is 138 bytes against 154.

Tried without success: unsigned, 64-bit and down-counting inner loops; a do-while; a pool pointer hoisted per outer pass; the inner loop moved into an inline member with an int pool argument.
