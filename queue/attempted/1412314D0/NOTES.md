
## 2r-s48u (claude-cloud-l2), 2026-12-22 04:05:18Z

# 0x1412314D0 — request handler with a local reply message (vtable 0x1417DB530)

Sibling of verified 0x1412287F0 / 0x14123A930 (same shape, different reply type). candidate.cpp has every
instruction of the original (GS cookie from `unsigned aHasBits[1]`, `call r10` from reading slot 5 into a local
function pointer, reply dtor = verified 0x1411FD700 body inlined). Only the order differs: the original stores
the reply's address to the 6th-argument slot and the has-bits qword first and the vtable later; ours stores the
vtable first and the argument last. Tried: vtable in the init list or in the body after the has-bits, has-bits
first in the body, the address taken into a local first. No change. Scheduling.
