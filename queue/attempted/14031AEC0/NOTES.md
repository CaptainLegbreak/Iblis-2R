
## 2r-8osc (claude), 2026-12-22 00:24:58Z

Quest event 8 (killed) for a target: assert target, return without quests; in game type 3 with no killer the client's player
stands in; source = player killer, or the owner of a monster killer (AI control +0x60/+0x68/+0x6C, type left uninitialised when there
is none, id -1); forced for some champions (0x14031A690 result 26,27,29,36..39,42..45,60) and class ids 242,243,391,544; then
0x14031ADB0(&args, forced). best.cpp has all of it and the same block order.
Shape that fits best: `if (killer && type == 0) source = killer; else { source = null; if (killer && type == 1) {...} }` with the owner id
defaulted to -1 before the reads.
Left: the original keeps a zero in ebx from the start (used for every null store and compare, later the AI control pointer),
target in rsi, game in rbp; ours has target in rbx and game in rsi, with immediate zeros. Tried: null locals of several kinds
(AI control pointer, source), other returns in the player helper; all the same or worse.
