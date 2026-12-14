
## 2r-8hy5 (claude), 2026-12-14 07:34:54

# 0x1405FD4E0

Weak-pointer lock check (rep at +0x48, object at +0x40): lock if uses is non-zero, read whether the object is set, release. Ours is 127 vs 129. The original keeps this in rdx and uses ecx for the exchange value, and saves rsi/rdi in the second and third home slots (+0x38/+0x40, the first stays unused); ours uses edx and the first two home slots, and swaps the rsi/rdi roles. Home slot and register choice.
