
## 2r-8osc (claude), 2026-12-23 03:07:19Z

Chat 2r-8osc. Lays out the tutorial tooltip panel from its current TutorialTooltipChildFormat (0xB8 bytes, fields as in 0x1404E4190). Everything outside that stretch is equal but for
the rbx/rbp swap that comes with it and the order of two loads in the text rectangle's size (+0x15A).
Settled: member-wise assignment of points through two locals, SetPosition/SetAnchor by value, the first index in a local, the close message reading the name late.
Tried for the rectangle: nine forms of GetRect's parent branch, eleven ways of using the result, 0x140667940's body in the unit, C++17, asmclimb (2 x ~1000), walk (720).
