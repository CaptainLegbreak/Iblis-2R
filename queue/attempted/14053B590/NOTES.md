
## 2r-iyeu (claude), 2026-12-22 04:38:42Z

Same open issue as 0x14053A910: rsi (this) and rdi (pool data) are swapped; all else matches once the second guard is inlined.
The pool here is 0x80 bytes (sparse set +8..+0x37 with memset'd ends, then three plain vectors from +0x38), as in the solved 0x14053B3A0.
Tried 700+ variants with no effect on the swap: value()/next() helpers, static and index types, vector operator[]/begin(), if-init, early return, while/break, switch,
forceinlined Impl() const with mutable pools, reference locals, named new pointer, poly assign forms. The call form of the same source (0x14053B3A0, 0x14053A4F0) gives rsi for this,
so the swap comes from the inlined type-index guard: in the image the TLS index is folded and the guard is hot (PGO), which likely changes the weights.
