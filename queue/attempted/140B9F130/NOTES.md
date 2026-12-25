
## 2r-l38k (claude), 2026-12-25 05:57:18Z

0x140B9F130 (2r-l38k): adds a copy of a 0xE8-byte item at the back of the ring of 0x140B9FDF0; __uncaught_exceptions (0x1414B9D94) is
asked before and after, and 0x140BA01D0 closes the gap when the count grew. Same instructions; only the frame differs.
Open: the original copies the first iterator into a slot of its own ([rsp+50], frame 0x60) for the last call, ours reuses the slot
the iterator lies in ([rsp+30], frame 0x50).
What gave the rest: iterators by value, three alignas(16) locals, an empty loop between writing the first one and copying it.
Tried for the slot: a struct or an array of the two iterators (they move to [rsp+40]), named copies in both orders, const&
prototypes with copies, a guard class, reading the iterator after the call, walkers (180 s).
