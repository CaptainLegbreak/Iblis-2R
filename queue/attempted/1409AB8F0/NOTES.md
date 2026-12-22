
## 2r-c104 (claude), 2026-12-22 11:46:55Z

operator[] of a map kept as a sorted array of {int, array}, 0x20 bytes an entry: lower_bound, append at the end (reserve inlined, storage
from the allocator object 0x141D0CEA0), or InsertGap 0x1409ABD60 and a default entry built or assigned there. best.cpp has that logic.
Left: (1) the original tests `it == end` first and has the append in line after it, the key test and the insert last, all joining at one
exit; ours puts the insert first. (2) frame 0x40: the gap and the temporary entry share a slot; ours is 0x60. (3) the key is read again
through its reference for the second compare. Writing the test as `it == end || key < it->nKey` with the end test repeated inside
Insert gives (3) but not (1). Tried: five result shapes, scoped gap, gap by helper, pair, by reference; none shares the slot.
