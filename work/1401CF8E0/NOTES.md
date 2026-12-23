# 1401CF8E0

Run 3 table 0x141628858 (D2Client). Client skill callback table; matched neighbours 1401CF820 and 1401CFE60 are one-argument unit handlers calling 140076480 and 1400D0DB0. Unit layout: +0x124 flagEx, +0x1BD version. Slot 38 sits between them. Guess: D2Client unit skill callback, likely a state/target handler with signature `(D2UnitStrc* pUnit)`.


## Round 24 attempts
- Attempt 0 (compile error): missing D2Assert.h include path in first run; not counted as source attempt.
- A1: initial reconstruction of target with all callees, target-guess assertion layout, and saved callbacks; DIFF 642/606 B; with 3 LTCG dropped-arg setups 621/606.
- A2: corrected D2UnitStrc offset +0x48 gap and +0x4C frame field, 8-argument event call; DIFF 601/606 B (580/606 with LTCG drops).
- A3: same best source after offset fix; DIFF 601/606 B.
- A4: explicit event-field initialization; DIFF 600/606 B (579/606 with LTCG drops).
Best: candidate.cpp restored to A2/A3 601 B vs 606 B target; target 152 instructions, best candidate 145 instructions.
Blocker: target uses a complex inline event callback around 1401B82C0 with stack event layout and caller-shadow spills, while both matched neighbours are simple one-argument target-state handlers. Exact source cannot be recovered in 5 attempts; not equal.
