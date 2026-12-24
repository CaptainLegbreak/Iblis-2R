
## 2r-l37k (claude), 2026-12-24 03:37:51Z

# 0x1403DF170 notes (2r-l37k, 2026-12-24)

Spawns a Desecrate herald: level id and region checks (two log messages through 0x140BD1C10), slot from 0x1403DDAC0 /
0x1403DDB40, herald spawn through 0x1403DEE80 when the room's level is that level, an entry pushed with 0x1403DFCA0,
then packet 0x5A/0x19 to every client after the inlined anti-tamper check of 0x14033F8A0's address (module range at
0x141D68230, encode table 0x141717CC8, decode as in 0x140172B80). candidate.cpp has the same 213 instructions.

- Blocked by the project-wide open item: the guard byte's `add cl,4; sub cl,4` between 0x140078480 and 0x140078490.
  Volatile loads/stores, two-step casts and `_addcarry_u8`/`_subborrow_u8` all fold away here too.
- The null-region guard value is the literal 0xEF (0x68 encoded); the encode xors 0xCE on the zero-extended 64-bit value
  (`movzx edx,al; xor rdx,0xce`), so the index variable is size_t in the original.
- Also left: r14/r15 swapped (room vs slot), the herald-result branch layout (the original keeps the id in ecx and lays
  out the shared `return false` right after the 0x1403DEE80 call), and the null read (`xor eax,eax; movzx eax,[rax]`
  inside the branch; ours hoists a zero register).
