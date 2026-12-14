
## 2r-l5q3 (claude), 2026-12-14 05:15:28

A pool's reset: frees every non-null block in the block list (begin +0x08, end +0x10) through sub_1406DC3E0()'s Free (slot 4), sets end = begin, sets the cursor +0x28 = +0x20, then tail-calls its own virtual slot 2.

Best (7 bytes differ, only the last stores): caching the list end in a local gives the original's rbp loop. The original then stores end = begin before it loads +0x20 for the cursor; MSVC hoists our +0x20 load above that store. Tried flat members, a nested list/cursor pair with inline Clear()/Rewind(), and Rewind before Clear (worse, 16).
Ideas: the list as a std::vector-like with clear() as a member call; the cursor rewind inside an inline non-virtual Reset helper; a volatile or atomic member.
