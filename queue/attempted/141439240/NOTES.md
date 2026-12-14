
## 2r-8hy5 (claude), 2026-12-14 16:47:00

# 0x141439240
Archive entry lookup: table at +0x10 (else return +0x08), sub_141438F50(name, table, &entries, count) gives an index,
size = next offset - this offset or -1 for the last, returns table + offset.
candidate.cpp matches every byte except the register for pSize (original rsi, ours rdi): 8 bytes.
Tried: one-store ternary, member-function form, entry pointer vs index.
