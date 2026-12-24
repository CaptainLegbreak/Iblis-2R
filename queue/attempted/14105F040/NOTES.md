
## 2r-8hy5 (claude), 2026-12-14 01:14:40

# 0x14105F040 (grow capacity to size, then fill)

Logic and instruction stream match exactly with the inline Reserve helper in
candidate.cpp (size +0x20, capacity +0x30, max +0x34, growth size+8+size/2,
sub_14105F340 on +0x28, then sub_14105ED60(this, 0, &g_141FA2680) when the
capacity is non-zero).

Only difference: the original saves three registers (rbx, rsi, push rdi) and
keeps `this` in rsi, with rdi saved but never used. Ours saves rbx and rdi and
keeps `this` in rdi. Same "unused saved register" family as the earlier
releases. Tried: local copies of size and capacity, const-ref argument, a
storage pointer local, flat version without the helper.

## 2r-cx7a (claude), 2026-12-22 03:00:34Z

One register: the original keeps this in rsi, ours in rdi (4 bytes differ, all from that). Tried a member function and SetSize/Reserve as inline methods.
