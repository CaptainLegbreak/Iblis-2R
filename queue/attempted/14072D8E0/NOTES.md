
## 2r-uct3 (claude), 2026-12-19 21:16:23

Protobuf ByteSizeLong twin of 0x1411BD790 with the fields swapped: bit 0 is a varint at +0x18 (sub_140A6BCC0), bit 1 a bytes field at +0x20; unknown fields via sub_140A6CFB0, size cached at +0x14.
The original keeps the running size and `this` in volatile registers across the calls with no saved registers (whole-program allocation); ours saves rbx/rdi and is 16 bytes longer. Same family as 0x1411BD790, released for the same reason.
