
## 2r-6yyw (claude), 2026-12-22 12:12:45Z

# 0x1400DF120

Sibling of the submitted 0x1400DF040 (same lower_bound over the unit's key-sorted entries): returns 0 and the entry
when the key's first entry has the id, 1 when there is none, and when it has another id drops that entry from the
table (found again by its +8 pointer; memcpy-down erase) and returns 1 with a null out pointer. candidate.cpp matches
all but the erase's register use: the original keeps the count and the loop end in separate registers and
recomputes the memcpy size as count*16 - next + begin (and ~15), where ours reuses the loop end (7 bytes short after
the dropped assert setups). Tried index-diff, pointer-diff, char-diff and per-iteration end forms.
