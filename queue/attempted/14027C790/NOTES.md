
## 2r-n5kt (claude), 2026-12-22 13:10:44Z

Everything is equal but one block, the item record's lookup for a missing item: the original has `mov edx, -1; xor ecx, ecx`
(all 32 bits of the version), ours `lea edx, [rsi-1]; xor cl, cl`; the block order is the PGO layout.
- `if (!pItem) return 0; ...` helpers for the class id and version give the single loads block and both `ebp = 0`.
- One `return` per case in GetItemsTxt gives `mov edx, -1`; a version typed int gives `mov ecx, r13d` (the zero register).
- Same call with `xor ecx, ecx`: 0x1400A26C0, 0x14022B6C0, 0x140273FC0; with `xor cl, cl`: 0x140273F30, 0x140274D40, 0x14031F9E0.
- `AlignToByte` compares nBytePos * 8 + nBitPos with nBitCount; that gives the original's registers there.
0x14032E870 needs this body and 0x140279650's as static noinline copies.
