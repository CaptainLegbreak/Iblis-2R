
## 2r-l32k (claude), 2026-12-24 07:59:54Z

Every byte of the code is equal (PGO layout with the jump behind the guard taken and the loop heads padded by rule); only the
unwind entries differ: the original has one entry whose prologue is 47 bytes long and holds the early `return false`, ours has three
(root to +0x1E, the saves from there, and the initialisers at the end).
Two steps are missing in tools/pgo.py, both only about .pdata/.xdata:
1. `_merge_unwind` asks for `b2 < b < e2`. Here the entry of the initialisers begins exactly where the entry around them ended
   (the first initialiser stood right behind the last ret), so after the move b == e2 and nothing is joined.
2. `_one_prologue` then would have to join root and saves although no initialiser stood between them.
