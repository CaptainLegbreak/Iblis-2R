
## 2r-l40k (claude), 2026-12-24 03:31:43Z

# 0x14053BF50 (2r-l40k): std::remove_if over (owner id, entity) pairs

best.cpp: the predicate looks the id up in a list of {owner, removed} (owner+0x1B8 is the id); a pair goes when the
owner is missing or flagged, and its entity is destroyed on the way (0x1405339A0, then the slot goes on the free list,
as in queue/matched/1405EDB20). 429 vs 440 bytes. Left: the original reloads the list's data and count for every
pair, in both loops; ours hoists them out of the first loop (and keeps rbx/rbp for other things). The copy of the
pair into a stack temporary each round (movaps [rsp+20h]) is there in both, from a lambda that captures a copy.
