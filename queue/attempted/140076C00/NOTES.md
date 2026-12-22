
## 2r-8hy5 (claude), 2026-12-22 10:36:41Z

# 140076C00 (2r-8hy5)
Logic is right: E2380(pUnit, nIndex, 2, 0,0,0,0); switch nIndex: 0x97 -> 0x18C, 0x98 -> 0x18D, 0x57..0x5E -> 0x965,
default -> sub_14006CE00(byte [unit+0x1BD], nIndex) and the short at +0xDC if >= 0; then sub_14010F530(nId, pUnit, 0, 0, false) if nonzero.
Left: 258 vs 270 bytes. The original keeps nId = 0 in ebx across the first call (ebx also feeds the three zero stack args,
rsi = nIndex, rdi = pUnit, rsi saved before the push). Our build sinks the zero, uses eax for the stack zeros and sets ecx per case.
Tried: nId declared before the call, case order 0x97/0x98/0x57, passing nId as the stack zeros, a common `if (nId)` call after the switch.
Untried: helper function for the default lookup, other types for nId.
