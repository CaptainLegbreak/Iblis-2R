
## 2r-9zy1 (claude), 2026-12-20 13:05:15

# 0x1407E4A80: make a counted block (object 0x1407E4870's class, vtable 0x1417557E0) holding a copy of the data

candidate.cpp has the logic and the layout right: capacity max(n,16)+16 rounded to 16 (hook 0x141DE7268 or
0x1407E2F70, alignment 16; none when 0), the 0x28-byte object (alignment 8), the last 16-byte row zeroed (memset
gives the xorps/movups), memcpy when there is a source, refs 0, size:31 with the owned bit (bts), capacity at +0x18,
block at +0x20, lock inc; on failure the one that was allocated is freed and the result is null.
315 vs 296: the original pushes rbp, rsi, rdi, r13, r14, r15 and saves rbx later; ours saves rbp/rsi/rdi in the
home area. Its registers: r14 = capacity, rsi = result, r15 = source, rbp = size, rdi = block, rbx = object,
r13 = ~15. Ours: esi = capacity, r14 = result. `!n ? nullptr : Alloc` got the branch order right.
