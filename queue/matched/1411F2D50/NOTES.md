# 1411F2D50

pbgen draft is correct except LTCG normalization. Ours is 220 B; original 213 B.
After LTCG removes the dropped first argument setup `lea ecx,[rdx-9]` (3 B), ours is 217 B.
The remaining 4 B are a near `jne` (6 B) where the original has the short `jne` (2 B): removing the 3-byte `lea` moves the branch to exactly -128 and the retail LTCG also re-encoded it short, but tools/ltcg.py removes bytes without re-encoding branch sizes.
Source forms tried to avoid the `lea` (tag>>3, GetTagFieldNumber, tag+2, local const, etc.) all constant-fold back to the same `mov edx,0xa; lea ecx,[rdx-9]`.
Recommended tools/ltcg.py change: after removing dropped-argument setup bytes, re-layout/re-encode intra-function branches to their shortest form (rel8 -> rel32 shrink) before comparing.
