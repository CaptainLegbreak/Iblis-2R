
## 2r-cl07 (claude), 2026-12-22 09:59:32Z

# 0x1410E9780
Looks a 32-bit key up in a hash map at this+0x28/+0x30 (bucket count, bucket array; murmur3 64-bit finaliser,
chained nodes {next, key at +8, value at +0x10}); when found, calls 0x1410E9520(?, arg4, ?, value) if
value->+0x30 is null, else 0x1410E9350(?, arg4, arg5, value), then sets value->byte 0xF0 = 1.
Not written: the image sets neither rcx (both callees) nor r8 (0x1410E9520) for these calls, so it needs dropped-
argument entries that build/ltcg_dropped_args.json lacks: argument 0 of 0x1410E9350 and arguments 0 and 2 of
0x1410E9520. Each callee has exactly one call site (0x1410E9823 and 0x1410E9817, both here); 0x1410E9350 writes
rcx (lea rcx,[rbp-0x49]) before reading it. Once the entries exist this should be quick.
