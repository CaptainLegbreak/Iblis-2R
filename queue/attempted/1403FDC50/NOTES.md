
## 2r-l39k (claude), 2026-12-23 22:47:35Z

0x1403FDC50 (2r-l39k): Teleport-style hit (owner alive check, level teleport mode, valid-skill flag, then 0x1403F8460).
candidate.cpp is the same size and the same instructions except the owner and the valid-skill flag swap rsi/rdi
(the original also runs the dead check on rax before the copy). equiv.py refuses it only because the static-path
coordinate copy reads half of a stack slot. A 6-minute permute walk found nothing.
