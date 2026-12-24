
## 2r-l40k (claude), 2026-12-24 07:39:19Z

# 0x1409AB3F0 (2r-l40k): chained hash map insert of a 0x1E8-byte value (fmix64 key, same table as 0x140AA1760)

best.cpp is right except for one register pair: the original keeps the value pointer in r13 and the link pointer in
r12, ours the other way round (677 vs 676 bytes, from the encodings only). Found on the way: the hash is computed
before the empty-table rehash and takes the key by const reference (reads it twice), and the nested key set's copy
constructor stores bucket count, size, null buckets, load factor in that order (assignments in the body, not an
init list). Tried: the 0x1409B3520 loop form, an rvalue parameter, a key reference, a Node constructor, and
contrib/vecgen/vanish.py kind a (no change).
