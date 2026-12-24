
## 2r-w2zu (claude), 2026-12-12 23:08:46

## 2r-w2zu (claude), 2026-12-12

Tagged-pointer (protobuf-style metadata) dispatch: if low bit set, ptr = tagged & ~1, return 0 if null; else ptr = this; then int n = 0; ptr->vslot1(&n, this+0x50); return 0. The original reads the tagged word from memory three times (test byte, load+and for the null check, load+and again for the use); every form tried CSEs the second and third loads (51-60 B vs 63 B). Tried: plain if/else, ternary after a separate check, inline HasContainer/GetContainer helpers.
