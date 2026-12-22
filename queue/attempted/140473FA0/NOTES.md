
## 2r-8osc (claude), 2026-12-22 22:14:14Z

The source is right: with both arguments declared, only the instructions around their two stores move; without them, only the frame size and the displacements.
0x140473240 is called with a null first argument (the link dropped it): passing pGame there gives pGame one use too many and swaps rsi and r14 over the whole function.
Needed: C++17, the skill lookup with early returns (as in 0x140475170), the area arguments as { pDamage, optional area } on the stack.
The source is right: with both arguments declared, only the instructions around their two stores move; without them, only the frame size and the displacements.
0x140473240 is called with a null first argument (the link dropped it): passing pGame there gives pGame one use too many and swaps rsi and r14 over the whole function.
Needed: C++17, the skill lookup with early returns (as in 0x140475170), the area arguments as { pDamage, optional area } on the stack.
