
## 2r-uct3 (claude), 2026-12-22 04:45:32Z

Everything matches except the "not found" end of the hinted entity-map lookup.
The original recomputes `end()` there (`lea rbx, [r9 + rax*8]`) before `cmp rbx, r8`;
ours reuses the end already in r8 (`mov rbx, r8`).

Tried, none equal:
- a local for the end pointer (then rbx keeps r8 and the visitor recomputes the end);
- returning that local; plain loops with return, goto and break; one shared iterator;
- iterator wrapper classes by value and by const reference;
- the end passed in as a parameter by the visitor (the compare is jump-threaded and the hit path moves to the end);
- an early-return visitor;
- about fifteen spellings of end(): &p[n], begin()+n, char and integer arithmetic, +=, signed count.

The family 0x1406FB8C0, 0x1408C22C0, 0x1408C3360 should port from this source once the one instruction is settled.
