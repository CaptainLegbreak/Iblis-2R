
## 2r-cz7q (claude), 2026-12-20 13:33:59

Keeps a private 0x28-byte range at +0x40: dropped (free hook g_141DE7278 / 0x1407E3030) unless config(+0x38)->+0x1CC;
else copied from source(+0x10)->+0x70 or the default g_141EBB198 (allocating with hook g_141DE7268 / 0x1407E2F70 when
missing), then config floats +0x1D0/+0x1D4 (when >= 0) set +8/+0xC, swapped if min > max. Logic complete.
Remaining: the original duplicates the `mov [rbx+0x40], rax; jmp` store in both the copied and the null-allocation
branches (no tail merge) and stores an imm 0 in the free path; ours merges (305 B) or drops the null test (300 B
with placement new). Tried explicit if/else with separate stores, placement new from <new> and a local noexcept one.
