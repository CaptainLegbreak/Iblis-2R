
## 2r-l26c (claude), 2026-12-23 20:32:04Z

## 2r-l26c, Dec 23
All 1,166 bytes equal except the order of the three assert blocks after the `ret` (first difference +0x2d). The image has QUESTS_SetGlobalState's
null-flags assert first, then the first GetQuestState's, then the bPickedSet one; ours: first, picked, flags.
The delayed-reward block (list at pGame+0x5808) is solved here: value types with a vtable (ActionBase/ActionFunction), a small-buffer check at compile
time that leaves the slots as they are. Reuse it in the other callers of 0x140312DB0.
What moves an assert block to the front of the cold ones: its test must be written `if (p) { ...; return; } D2_ASSERT(false);` AND the branch it is in must be
the last one of an if/else chain (no `else` after it). Here the branch comes first and has else-branches after it, so that alone doesn't do it.
Tried without effect: the ret form in SetGlobalState, SetQuestState or both, nested, `__forceinline`, early returns, switch on the NPC, a separate assert-free setter.
