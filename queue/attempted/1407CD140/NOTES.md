
## 2r-l32k (claude), 2026-12-24 07:59:54Z

Every byte of the code is equal (PGO layout with the jump behind the guard taken and the loop heads padded by rule); only the
unwind entries differ: the original has one entry whose prologue is 47 bytes long and holds the early `return false`, ours has three
(root to +0x1E, the saves from there, and the initialisers at the end).
Two steps are missing in tools/pgo.py, both only about .pdata/.xdata:
1. `_merge_unwind` asks for `b2 < b < e2`. Here the entry of the initialisers begins exactly where the entry around them ended
   (the first initialiser stood right behind the last ret), so after the move b == e2 and nothing is joined.
2. `_one_prologue` then would have to join root and saves although no initialiser stood between them.

## 2r-l34k (claude), 2026-12-24 08:19:54Z

All 605 bytes are equal with the layout "the jump behind the guard taken, loop heads padded by rule"; only the unwind data differs.
The original has one entry whose prologue (0x2F bytes) includes the early return and the two late saves. Ours has three: the root, a
chained one from +0x1E with the same two saves, and a chained one for the static guards' initialisers that stand at the end in a unit build.
1407CC450 has the same prologue in one entry, from a parameter whose address is taken, but no static guard. So it needs either a source
that gives one entry with guards in the function, or a judge that accepts the root plus such chained entries for the original's one.
The unused first parameter is spilled to its home slot, and FindMember's result is written there (the parameter reused).
