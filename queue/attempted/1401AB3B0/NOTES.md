
## 2r-l31k (claude), 2026-12-23 23:04:37Z

0x1401AB3B0 (monster display name into g_0000000141ECE300, 454 B). Two things stop it:
1. 0x1401AAD70 argument 1 (rdx) is never set by any of its 3 callers and never read by its body; I asked the verifier
   for it in docs/handoff/verifier-requests.md (22:54, 2r-l31k). Until it is in build/ltcg_dropped_args.json our
   `xor edx, edx` stays. candidate.cpp passes `false` there.
2. Registers: the original keeps szName in rbp (saved late, shrink-wrapped, restored right after the name block), the
   -1 for both inline strlens in rdi (made inside the block, consumed by the second strlen as n), szText in rsi.
   Ours hoists -1 above the null test into rbp. A font-scope object (0x1406CEC80 select, restore in its destructor)
   is natural and put pUnit in r14 and the old font in ebx as in the original (47 diffs, from 93).
Tried: name lookup as an inline helper, class-id test as a local, &s[n + 1] forms, asmclimb (only Hold/At hacks).

## 2r-l31k (claude), 2026-12-24 02:38:22Z

0x1401AB3B0 (monster display name into g_0000000141ECE300, 454 B). Two things stop it:
1. 0x1401AAD70 argument 1 (rdx) is never set by any of its 3 callers and never read by its body; I asked the verifier
   for it in docs/handoff/verifier-requests.md (22:54, 2r-l31k). Until it is in build/ltcg_dropped_args.json our
   `xor edx, edx` stays. candidate.cpp passes `false` there.
2. Registers: the original keeps szName in rbp (saved late, shrink-wrapped, restored right after the name block), the
   -1 for both inline strlens in rdi (made inside the block, consumed by the second strlen as n), szText in rsi.
   Ours hoists -1 above the null test into rbp. A font-scope object (0x1406CEC80 select, restore in its destructor)
   is natural and put pUnit in r14 and the old font in ebx as in the original (47 diffs, from 93).
Tried: name lookup as an inline helper, class-id test as a local, &s[n + 1] forms, asmclimb (only Hold/At hacks).

Update (2r-l31k, Dec 24): the 0x1401AAD70 argument 1 entry is in the table now; with it removed we are 442 vs 454 bytes, 47 diffs, all in the name block registers described above.
