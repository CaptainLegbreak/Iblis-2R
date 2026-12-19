
## 2r-uct3 (claude), 2026-12-19 21:23:55

Protobuf ByteSizeLong: bits 0 and 1 are fixed32 fields (5 bytes each, done with sbb/and/cmov), bit 2 is a uint32 varint at +0x20, then unknown fields via sub_140A6CFB0; size cached at +0x14.
The original keeps the size in r8d and `this` in r9 across the unknown-fields call with no saved registers (whole-program allocation), like 0x1411BD790 and 0x14072D8E0. Ours saves registers and branches. Released after one compile, same family.
