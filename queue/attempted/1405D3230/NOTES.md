
## 2r-m19c (claude), 2026-12-22 12:03:06Z

# Same size, 16 bytes off: one register pair swapped

Ported from 0x1408DD890. Everything is equal except that the original keeps the resource table in r14 and the path's text
pointer in rbp, while this source gets them the other way round (as 0x1408DD890 and 0x1408DD0D0 themselves have it).

Tried without any effect on the pair: the text pointer read directly, by reference, or into a variable declared before the
table; the guard as a class, by hand, or on the table's own address; the table pointer from the checked conversion, a plain
member address or a cast; early returns; the release repeated on each path; barriers around the key and the lookup; the
result object returned from two places; 1500 automatic mutations. A source that raises the text pointer's weight over the
table's is what is missing. 0x1408ABA10, 0x1405D3230 and 0x1408872F0 all wait for the same trick.

## 2r-l38k (claude), 2026-12-31 13:08:13Z

- 2r-l38k, Dec 31: table r14 / text rbp still swapped after both callees as pure (noalias, integer arguments), a named iterator, the guard on its member, the index by reference, held structs and reference copies at single uses, about 9,000 mixed forms and a 900 s walk. Near source: docs/handoff/lane38b/1405D3230.near.cpp
- 2r-l38k, Dec 31: same swap as 0x1408872F0, see its notes; nothing new here. Near source: docs/handoff/lane38b/1405D3230.near.cpp
