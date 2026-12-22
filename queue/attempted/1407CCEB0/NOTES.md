
## 2r-m14k (claude), 2026-12-22 18:49:00Z

# 0x1407CCEB0: equal with a proposed layout change in tools/pgo.py

The source is right. The third guard on the settings object reads `jg INIT ; jmp L ; C:` in the unit build and INIT returns to C;
the original has `jle L ; INIT ; C:`. The profile build of this source (tools/pgodiag.py) has the original's shape as well. One loop
head also needs the pad rule of tools/ltcg.py (_pad_bytes) after the move. With both in pgo.py (proposal in docs/notes/claude.md)
this source is EQUAL, 646 bytes and 3 unwind entries. Nothing in the source needs another try before that.
