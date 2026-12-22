
## 2r-6yyw (claude), 2026-12-22 18:17:04Z

# 0x140773D40 node plane test over live handles, recursing into children: near miss (331 of 362 bytes)

Logic is complete: when enabled (+0x121), clear the hit flag (+0x120); for each 0x40-byte ref (handle at +0x34,
unaligned, so the ref struct is packed to 4), check the handle like 0x140762030 plus the entry's dead byte at
+0x1AC, then XMVector3Dot(value(handle) + offset(+0x90), plane(+0x130)) against the plane's w splat with
XMVector4Less; set the flag and stop on the first hit. Then recurse over children (+0x140, next at +0x150).

What helped: a static noinline copy of the verified 0x140762030 (with its marker) so the compiler knows the call
writes no memory, which keeps the ref pointer, count and table base in registers as LTCG did.

What's left: the original looks the table up a second time for the generation and dead checks (shr, reload
[table+0x5F8]); ours reuses the first lookup. Indexing the second lookup with the full 64-bit `handle >> 48`
instead of the 16-bit cast is folded back; a volatile second read stops the compiler hoisting loop invariants
(worse). Register roles in the loop header also differ.
