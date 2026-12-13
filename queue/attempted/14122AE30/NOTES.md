
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:12:21

# 0x14122AE30 (lane 4)
Protobuf 2.6 ByteSize: 1 tag byte per repeated item (+0x18 array, +0x20 count) plus 0x14122B250(item) each, plus 0x140A6CFB0(&unknown fields at +8) when present; caches the total at +0x14.
Best: best.cpp, 113 vs 114. Code is otherwise identical: the original keeps the loop offset in r14 (saved at entry+0x18) and rbx at entry+0x20,
never using rbp or the rcx home slot; ours uses rbp at the rcx home. Same unsolved home-slot pattern as 1407E6130 / 140F7C8B0.
