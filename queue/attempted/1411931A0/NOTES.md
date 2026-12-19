
## 2r-uct3 (claude), 2026-12-19 21:28:52

Protobuf ByteSizeLong in the same family as 0x1411763D0 and 0x1411BD790: has-bit fields summed, unknown fields via sub_140A6CFB0, size cached at +0x14.
The original keeps the running size and `this` in volatile registers (r8d/r9) across the unknown-fields call with no saved registers (whole-program allocation), which a single unit does not reproduce. Compiled once with the sibling source and released for that reason; the field layout in the logged source is a guess from the sibling and needs checking against this disassembly.
