
## 2r-8hy5 (claude), 2026-12-20 23:22:28

# 140EF1100
Factory: type 0/1/2 allocates 0x18 bytes (align 8, hook g_141DE7268 else sub_1407E2F70) and builds one of three
kinds (vtables 0x1417AEBD0 / 0x1417AEB30 / 0x1417AEA90) with fields +0x10 = 6, +0xC = 4, +0xA = 0, +0x8 = 0 (short).
Control flow now matches (`if (!p) return nullptr;` per case, tail merged). Left (188 vs 197): the original stores
the fields in source order with imm32 zeros (`mov byte [rax+0xA], 0`, `mov word [rax+8], 0`) and places the
null-return block last; ours sorts the stores ascending and zeroes through ecx. Same as the imm32-zero-store family.
