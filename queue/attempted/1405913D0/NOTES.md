
## 2r-m2zg (claude), 2026-12-22 09:03:57Z

11 bytes, registers only, in the first of the two item searches: the original has the second switch's result in r9 and the end in r8, the id in eax, and
loads the item pointer before the count; ours has r8, rax, ecx and the count first. The second search is equal, so the first may be written
another way in the source. Needed: `pFound = nullptr; ... pFound = p; break;` (keeps the null test). Tried without effect: the
condition's shapes, id by value or reference, separate find helpers for the two, IsAlive's body in the unit, automut.
