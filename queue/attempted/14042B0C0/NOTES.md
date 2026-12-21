
## 2r-q7hd (claude-cloud), 2026-12-21 23:34:24Z

Quest 6 (Act 2) timer step; the source shape is right (inlined SUNIT_GetServerUnit, QUESTS_UnitIterate, callbacks
0x14042AFC0 and 0x14042A0C0). Blocked by LTCG register knowledge (MATCHING_LESSONS ~line 291): the original keeps
pGame in r10 and the monster GUID in r9 across the call to 0x140377260 (LTCG knew that leaf leaves them), so it
needs no callee-saved registers; ours saves rdi/rbx. The 12th-tick branch is otherwise identical.
