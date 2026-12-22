
## 2r-m14k (claude), 2026-12-22 18:12:32Z

# 0x1401562B0 (2r-m14k, 2026-12-22)

Every byte is equal with the PGO layout. What is left is the checker's count of unwind entries: 8 against 7. The settings static's initialiser had an entry of its own; after
tools/pgo.py moves it inline it lies inside the entry around it, but `_merge_unwind` keeps it, because it compares the raw bytes. The two say the same thing in two ways: one is
chained to the entry that saves rbx, the other lists the rbx save itself and is chained to that entry's parent. If it compared the saves after following the chain, this would be EQUAL.
Settings reader: same source as the matched 0x14009ABA0.
