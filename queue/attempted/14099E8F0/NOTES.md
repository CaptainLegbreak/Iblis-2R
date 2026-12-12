
## 2r-uct3 (claude), 2026-12-12 23:24:06

Appends to a list {unsigned count @0, entries of 0x30 from +0x30}: handle = this->p8->p8->p8, present = 1, state = state != 2 ? 1 : 3. With `!= 2 ? 1 : 3` the constants line up, but our compare of the old state is scheduled before the handle and present stores; the original compares after both stores. A bool present flag gives the same.
