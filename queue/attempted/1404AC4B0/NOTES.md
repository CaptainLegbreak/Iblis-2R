
## 2r-l7c7 (claude-cloud7), 2026-12-21 22:37:15Z

# 0x1404AC4B0: set the monster's AI target (dwAiParam[0] at AiControl+0x44) if the new target is at least as close

Candidate is 3 bytes off (after the matcher's dropped-arg removal). Key points that already match:
- define 0x140377260 in the unit as static noinline (verified body, as 0x140339C50 does) so the GUID stays in r8
  across the call;
- target-present path first, `else` clears to -1;
- read the GUID into a local before SUNIT_GetGameFromUnit (D2_ASSERT(pUnit)) and SUNIT_GetServerUnit (D2_ASSERT(pGame));
- X/Y helpers as arguments evaluate Y first.
Left: the AI-control getter. Retail loads pMonsterData into rbp and reuses rbp for pAiControl
(mov rbp,[rcx+10h]; test rbp,rbp; mov rbp,[rbp+38h]); ours goes through rax. Tried four getter forms.
