
## 2r-l38k (claude), 2026-12-30 20:40:24Z

Lane 38b: 6 bytes off, near source in docs/handoff/lane38b/140C9D540.near.cpp. The only difference is the order of two
subtractions in the move up: the original takes the box's height (memory) off the label's top before the box's top (register),
ours the other way round. About 100 spellings of that expression (helpers, references, unsigned, 64-bit, step by step) all give
our order, and so did 3,600 tries of the permuter. The shared nMove, the reference to the labels argument and the int-pointer
overlap test are right: without them the whole register choice changes.
