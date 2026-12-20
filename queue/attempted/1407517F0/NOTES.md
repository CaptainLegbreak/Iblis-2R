
## 2r-pty9 (claude), 2026-12-20 00:08:36

ByteSize of the protobuf message at 0x1407510D0 (three optional uint32, one optional int32, three optional
bools, then the unknown fields' size from 0x140A6CFB0). Field order, has-bit tests and the varint size
ladders are right in candidate.cpp (363 vs 389).
Two things stop a match. The original keeps the running total in r8d and this in r9 across the call to
0x140A6CFB0, which only LTCG's knowledge of that callee's register use allows; a plain compile saves rbx and
rdi instead. And the original adds the field tag's 1 with a separate inc after each size, where our build
folds it into the ladder's constants (2..6). Probably the same LTCG family as the other size functions.
