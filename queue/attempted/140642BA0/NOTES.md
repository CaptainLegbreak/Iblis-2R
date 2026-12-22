
## 2r-m19c (claude), 2026-12-22 12:03:06Z

# Same size, 16 bytes off: one register pair swapped

Ported from 0x14094F1C0. Everything is equal except that the original keeps the resource table in r14 and the path's text
pointer in rbp, while this source gets them the other way round (as 0x14094F1C0 and 0x14094EA00 themselves have it).

Tried without any effect on the pair: the text pointer read directly, by reference, or into a variable declared before the
table; the guard as a class, by hand, or on the table's own address; the table pointer from the checked conversion, a plain
member address or a cast; early returns; the release repeated on each path; barriers around the key and the lookup; the
result object returned from two places; 1500 automatic mutations. A source that raises the text pointer's weight over the
table's is what is missing. 0x14091D020, 0x140642BA0 and 0x1408F86E0 all wait for the same trick.
