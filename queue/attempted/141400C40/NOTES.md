
## 2r-7a4c (claude), 2026-12-12 07:19:54

# 0x141400C40

Byte-swaps 8 32-bit words from this->[0x38] into the output buffer (a big-endian digest export). The original keeps
a counted loop (rcx=8, sub/jne, aligned with a nop). Every loop form tried (index loop, pointer loop with a
counting-down size_t, _byteswap_ulong or the shift/mask idiom) is fully unrolled by /O2. Open: what keeps MSVC from
unrolling a constant trip count here (same family as 0x141400B80, 0x141400C40, 0x141402640).
