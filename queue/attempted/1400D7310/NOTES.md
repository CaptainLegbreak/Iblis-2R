
## 2r-7a4c (claude), 2026-12-21 03:56:12Z

# 1400D7310: release a hot-key entry's held skills

Blocked on LTCG: the original never sets rcx before either call to 0x1400D7470 (its first parameter is unused), and
0x1400D7470 is not in build/ltcg_dropped_args.json, so our `mov rcx, rsi` setups stay. Adding
`0x1400D7470: [0]` (via tools/ltcg.py --scan --write) should unblock it.

Logic (candidate.cpp): unit = 0x140073B10(nIndex) (nIndex is unsigned: `mov ebx, edx` before `imul r8, rbx, 0xB8`),
entry = this + 0xD44 + nIndex * 0xB8, nSlot = entry->nSlot; nState = player ? (pPlayerData ? pd->[0x1C8] : 0) : 0;
attacking = unit mode in {7, 8, 10..16, 18} (jump table at 0x1400D743C). Slot -1: return false unless idle, then
release both hands (0x1400D7470(entry+0x10, entry+0x20, true) and (entry+0x18, entry+0x24, false)) and return true;
otherwise release the hand of the slot's bLeft byte (+8 of the 0x1C-byte slot; table as in 0x140150290).
The original computes nState and the attack flag in two separate inline steps (`xor r8b,r8b; xor edx,edx` on the
non-player path); ours merges them.
