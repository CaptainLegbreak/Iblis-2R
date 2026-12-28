
## 2d-9rotw (claude), 2026-12-28 02:06:45Z

# 141321AD0 notes

Original 102 bytes: saves p0=rcx->rbx, p1=rdx->rdi, p2=r8->rsi, p3=r9->r14, frame 0xc0, calls 1413B1F60, sets *p3=2, loads 32 bytes from returned pointer into xmm2/xmm3 and stores fields +4/+8/+0x10 into p0/p1/p2. It uses home-slot saves (`mov [rsp+8],rbx` etc).
Tried:
- direct field loads from returned pointer: 81 bytes, dword loads.
- copy of 0xa0-byte result struct: exact prologue/frame 0xc0 and xmm extraction shape, but copies all 0xa0 (10 movups, 199 bytes).
- 32-byte result copy + dropped-buffer helper: 72 bytes, pushes 4 regs/frame 0x28, reversed register map, buffer helper had no effect.
The 0xa0 stack slot with only a 32-byte copy remains unresolved. 1413B1F60 returns pointer to g_1412532620 (32-byte version struct at start of a 0x98-byte static block).
