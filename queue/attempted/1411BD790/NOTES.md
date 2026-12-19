
## 2r-uct3 (claude), 2026-12-19 21:15:30

Protobuf ByteSizeLong: a bytes field (+0x18, length at +8, tag + varint length + bytes), a varint field (+0x20 via sub_140A6BCC0) and unknown fields (sub_140A6CFB0); caches the size at +0x14.
The logged source has the same instructions and branch shape. The only difference is register allocation: the original keeps the size in r8d and `this` in r9 across both runtime calls with no saved registers (whole-program allocation), ours uses rbx/rdi with saves (154 against 152 bytes).
