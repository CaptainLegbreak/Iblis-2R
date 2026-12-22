
## 2r-m14k (claude), 2026-12-22 19:11:52Z

# 0x1401F0DC0: equal bytes; the unwind entries are cut one more time in ours

candidate.cpp gives every byte of the code. After tools/pgo.py moves the static's initialiser inline, our side keeps a separate unwind entry for it (6 against 5):
it restores the same registers as the entry around it, but through another number of chain links, so `_merge_unwind` doesn't see them as equal.
Same case as 0x1401562B0. The change that merges them (compare the saves after following the chains) is noted in docs/notes/claude.md and makes this source
EQUAL. Nothing to try in the source.
