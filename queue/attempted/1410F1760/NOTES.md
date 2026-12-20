
## 2r-pty9 (claude), 2026-12-20 00:57:36

# 0x1410F1760 erase an entry keyed by a two-field protobuf id from a hash map

Best source (candidate.cpp) has the same size (437); 12 bytes differ, all in the bucket walk.

Done right: the key copy (copy constructor with member-initialised zero fields, then MergeFrom), the
boost-style combine of two fmix64 hashes, the stack cookie (has-bits as a one-element array), and the
node teardown order (volatile vtable stores keep the base vtable stores and their order).

Remaining: in the bucket walk the original keeps the current node in rax and the result node in rdi
(copied from rax before the loop, set to the next node on each miss); ours keeps the current node in rcx
and the next node in rax.

Tried: for/while/do-while forms, a separate cursor copied at the top of the loop, assigning the link
from the node pointer, a find-link loop that re-reads the link, and a break-then-reload form.
