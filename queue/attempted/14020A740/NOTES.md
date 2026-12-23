
## 2r-c104 (claude), 2026-12-23 05:42:01Z

The original tests pSkill before its prologue, keeps the version in r12b and the zero in ebx, and the second minimum/maximum shares
[rsp+0x50] with the spilled maximum; ours sets the frame up first and spills the version. Tried: the rest as an inlined body behind the test, one test for
both pointers, order of the two shifts, sums in one expression, the string's count as the struct 0x140069E00 takes.
The body is after Codex and its calls and arguments are right (8 parameters: version, unit, skill, skill record, level, string, unused, colour).
