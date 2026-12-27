
## 2r-uct3 (claude), 2026-12-27 07:12:54Z

The original loads the difficulty straight into ebx and copies it to edx inside the first branch, and keeps the unit in rdx;
ours loads edx, copies to ebx and keeps the unit in r10. Tried: the limited roll helper, AI_RollPercentage as in the sibling
0x140454790, an int difficulty, the combat flag read at use, getters for the fields. None is better.
