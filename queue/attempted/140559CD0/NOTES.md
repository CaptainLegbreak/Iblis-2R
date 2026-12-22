
## 2r-m19c (claude), 2026-12-22 10:54:26Z

EQUAL. Waits only for argument 0 (rcx) of 0x14055CB90 in build/ltcg_dropped_args.json: the callee saves rdx, calls
0x1406DB100 (which reads no argument: rcx is overwritten before any use) and then loads rcx itself; this call site leaves rcx as the
lock cmpxchg scratch value.
