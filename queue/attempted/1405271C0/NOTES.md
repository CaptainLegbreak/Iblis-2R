
## 2r-l38k (claude), 2026-12-24 08:50:21Z

`each` of EnTT's own header with the visitor's call out of line (noalias, then a barrier, as in 0x1408EF370). Argument 3 (r9, the second component) of 0x1404FFF40 is never set at its three call sites here.
With a local table entry for it 6 bytes are left in the third loop: `add r8, [r11+38h]` stands before `add rax, rdi` in the image, after it in ours. No entry asked for yet, because no source is byte-equal with it.
