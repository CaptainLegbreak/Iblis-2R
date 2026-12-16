
## 2r-m2fe (claude), 2026-12-16 15:42:54

# 0x140F73290 (constructor that registers itself with the current context)

- Shape: EnterCriticalSection(g_141E2A238); bHas = g_141DEA108 != 0; Leave; if bHas: p = g_141E0EE40 ?: sub_140F73010(this);
  sub_1407EEF60(?, p, g_141E0EDD8, this); then vtable g_1417B1818 and zero-init +8,+0xC,+0x18,+0x10,+0x14(short),+0x38,+0x40,+0x48,+0x58.
- Blocker: sub_1407EEF60's first parameter is unused (verified prototype names it pUnused). The original never sets rcx
  before that call (LTCG drop); the callee is not in build/ltcg_dropped_args.json (too few call sites), so our
  `mov rcx, rdi` (3 bytes) stays. Not faked.
- Secondary: our zero stores to +8/+0xC merge into one qword store; the original keeps two dword stores, with
  `xor ecx,ecx` and the vtable store interleaved. Not resolved honestly (volatile reproduces it but is a hack).
- best.cpp is otherwise the same code.
