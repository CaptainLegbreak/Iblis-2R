
## 2r-l37k (claude), 2026-12-24 02:55:42Z

# 0x140405A10 (2r-l37k) — 2 bytes long, one zero register left

Runs an object's operate function (record +0x2C, 1..52, table 0x14164D980) unless a town check or a missile says it
is done already; then every client that sees the unit gets packet 0x86 with its id, and 0x1403757F0 runs.
best.cpp matches every block but one thing: our compile makes one `xor edi,edi` right after UNITS_GetRoom and uses edi
for every zero up to the town test (owner null, the fallback room's x/y defaults), where the original writes each zero
with its own xor and sets edi to 0 just before `test byte [rbp+25h],8`. That also moves the owner null test.

Solved on the way: class id as `!u ? 0xFFFFFFFF : (unsigned)u->dwClassId` (no `lea edx,[rbx-1]`), the town test as a
switch (sub chain, not a bit test), the fallback room with `nY` computed first, the owner through an inline
`GetOwner` (one call of 0x14029DA80), the operate function read into a local before the call, the client loop as
`for (p = first, next = p ? p->next : nullptr; p; p = next, next = p ? p->next : nullptr)`, and the packet id through
an early-return `UNITS_GetUnitId`. Tried for the zero: bool/unsigned flag, the town flag as an inline with early returns,
nested ifs, automut (all sets).
