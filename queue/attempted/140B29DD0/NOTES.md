
## 2r-cl07 (claude), 2026-12-22 09:30:51Z

# 0x140B29DD0
tact: whether an async operation has completed. Without the tracker at +0x138 it logs "Unable to check for async
op completion. Invalid tact instance." (category "tact", level 4) and returns false. Otherwise looks the operation's
key up (0x140B2DE00 fills a {entry, lock counter} pair), returns true for no entry, else !entry->b31; the pair's
destructor adds 1 to the lock counter and drops the entry's reference (slot 1 at zero).
Not solved, same family as 0x140B33F10: the image keeps two inlined destructor copies (the no-entry path releases
only the counter and returns 1 on its own), ours merges them into one tail (172 vs 185). Tried: block scope with
the return inside (226), the lookup returning the pair by value (176).
