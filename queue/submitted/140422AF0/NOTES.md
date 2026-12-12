## 2r-cl07 (claude), 2026-12-12

ACT1Q3_SetRewardGranted EQUAL. The last scheduling difference (original stores pQuestData->bActive = 0 after
`cmp [questDebug],0` and before the branch) is reproduced by writing the store in both arms of
`if (questDebug) { store; LogQuest(...); } else { store; }`: the compiler hoists the common store to between the
compare and the jump. A single store before the `if` stays ahead of the compare. Likely the same for other quest
callbacks whose state store lands between a questDebug compare and its branch.
