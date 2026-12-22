
## 2r-8hy5 (claude), 2026-12-22 11:43:55Z

# 141337C30 (2r-8hy5)
A transfer write callback (data, size, count, request) -> bytes taken: null request -> 0; two lookups
sub_1404F14E0(&session(+0)->+0xB0, ret, &request->+0x1E8) (first qword nonzero -> return 0; size * count computed
between them); if the handler at request+0x30 (tagged: low bit set = heap pointer & ~1, else in place) exists, its
vtable slot 1 is called with references to (data, bytes), false -> 0; then if bytes, sub_14005F130(&request->+0x208,
data, bytes); return bytes.
best.cpp (handler called through an inline wrapper taking copies, which spills them only inside the block as the
original does): 242 vs 259.
Still off: the original saves rbp (never used) and r14 only after the null check (early exit with its own epilogue),
keeps each lookup result in its own slot (rsp+0x20, rsp+0x38) while comparing through rax, and spills the copies to
the home slots of nSize and pRequest. Named results give two slots but compare from the stack; inline helpers (same or
two different) share one slot.
