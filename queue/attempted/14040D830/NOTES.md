
## 2r-l41k (claude), 2026-12-30 10:35:29Z

The source is complete: instruction for instruction the original, except for the dropped tenth argument of
0x14040CFF0 (in the table, argument 9). The two calls end in one shared call, so the argument is stored once on each of
the two paths, and tools/stackargs.py only takes one store for a call. Asked for in docs/handoff/verifier-requests.md
(2r-l41k, Dec 30). The Debug build passes true there.
