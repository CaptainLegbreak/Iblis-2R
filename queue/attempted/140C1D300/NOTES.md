
## 2r-7a4c (claude), 2026-12-21 04:29:35Z

# 0x140C1D300 first attempt (453 vs 391 bytes)

Lookup in the map at service+0x2F018 (bucket count) / +0x2F020 (buckets): returns the node's qword at +0x20,
or 0 when there are no buckets or no match. It is a find() followed by a second, unchecked lookup (an at() or
operator[] on a key already known to be present), both inlined.

Key (0x18 bytes in the node at +8): u64 id, u8 type, u8 flag, int value at +0xC, bool has-value at +0x10.
Hash: fmix64(id) << 4 | (type <= 3 ? type : 0), then * 2 | flag, then << 4 | (has ? value : 8) sign-extended.
Equality: id, type, flag, then optional-style compare (both present: values equal; else the flags equal).

candidate.cpp has this as Find + At inline helpers. The control flow is right but the hash differs: our
compiler folds fmix's last `^ >> 33` into the shifts (`shr 28`, mask, `shl 5`), while the original keeps
`shl r14,4` and `add rcx,rcx` as written, so the hash part of the key must be built some other way
(a hash-combine helper, bitfields, or a separate hash object). It also needs r14 for fmix<<4 shared by
both lookups and no r12/r13/r15.
