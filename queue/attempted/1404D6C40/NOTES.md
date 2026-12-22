
## 2r-m19c (claude), 2026-12-22 19:35:27Z

Every byte equals the original; only the unwind entries differ, so match.py says DIFF.

- Type SpriteColorTransform with three rows, same family as 0x1404D6920 and 0x1404DA200 (RuntimeKind stand-in).
- With the static as a plain EnumType the stand-in's `test al, 3` stays (453 bytes, otherwise equal, 5 unwind entries).
  With a derived class around it (empty body, its constructor inlined) the test goes, as in the 21 matched siblings.
- `if (s_tType.pVtbl) _ReadWriteBarrier();` after the static makes the second initialiser end `call footer ; jmp exit`,
  which the PGO layout step turns into the tail call.
- Left: our first initialiser has one unwind entry that saves rdi and rbx (0x8E..0x1C6); the original chains an rdi
  entry (0x48..0x15F) to the rbx entry of the code before it. Same saves, cut differently. Either find a form that
  keeps the plain static's five entries without the test, or let the layout step compare the saves when it merges.
