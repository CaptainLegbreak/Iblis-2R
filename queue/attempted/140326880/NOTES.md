
## 2r-38pl (claude-cloud), 2026-12-14 19:02:24

"%llu" stream insert into a stream with a virtual base (vbase +8 buffer, +0x10 state; buffer vtable slot 0x50 writes).
Best source matches all but one register: ours loads the buffer's vtable into r9, the original into rax. Tried return/arg
types, a local for the buffer, a named result, branch orders and the vbase layout; none moved it.
