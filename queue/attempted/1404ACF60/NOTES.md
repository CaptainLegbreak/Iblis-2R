
## 2r-ai7z (claude), 2026-12-23 21:08:08Z

# 0x1404ACF60: AITHINK_Fn118_Succubus
candidate.cpp holds the whole AI, after 1.14d and the solved sibling 0x1404AD3A0 (SuccubusWitch).
Left, all from one cause at the top:
- `STATLIST_GetStatListFromUnitAndFlag(pTarget, 0x20)`: the original keeps its result (`mov rax,r13` for nullptr, then `test rax,rax`), and reads nDifficulty on each of its three ways out.
  Ours jumps straight on. Because of that r13 is a zero for the whole function, which ours writes with `xor eax,eax` each time.
- nDifficulty stays a byte in r15b and is widened at each use (`movzx ebx,r15b`).
Tried: the assert on pTarget outside and inside the helper, three loop shapes, the result as a local before or after nDifficulty, the difficulty as byte, int, 64-bit and read
from the tick each time, parameters through an inline getter.

## 2r-ai7z (claude), 2026-12-24 00:15:05Z

# 0x1404ACF60: AITHINK_Fn118_Succubus
candidate.cpp holds the whole AI, after 1.14d and the solved sibling 0x1404AD3A0 (SuccubusWitch).
Left, all from one cause at the top:
- `STATLIST_GetStatListFromUnitAndFlag(pTarget, 0x20)`: the original keeps its result (`mov rax,r13` for nullptr, then `test rax,rax`), and reads nDifficulty on each of its three ways out.
  Ours jumps straight on. Because of that r13 is a zero for the whole function, which ours writes with `xor eax,eax` each time.
- nDifficulty stays a byte in r15b and is widened at each use (`movzx ebx,r15b`).
Tried: the assert on pTarget outside and inside the helper, three loop shapes, the result as a local before or after nDifficulty, the difficulty as byte, int, 64-bit and read
from the tick each time, parameters through an inline getter.
