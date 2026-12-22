
## 2r-l11q (claude), 2026-12-22 08:30:50Z

# 0x140C7DED0 (2r-l11q): the login reply handler (BGSLoginCallback.cpp)
What it does is settled and in best.cpp: `Result { int nError; String tMessage; int nState = -1; }`; on success two strings
(+0x30 and +0x60 of the reply) are assigned to the client's status (+0x5A8, +0x5D8), then the code is compared with the
literals "403" (and the reason with "replication_pending" -> state 2), "400" -> 3, "200" -> 0, else 1. The state goes to
[client+0x60]+0x508538; if it is not 1 or 2 the callback at +0x630 (blz::function, slot 1) gets the Result and the bool
at +0x658 is cleared. Everything after the comparisons is byte-equal, and so is the start once the string sets its size
before its data pointer (63 + 1 bit capacity).
Open: the shape of the four inlined comparisons. The original has `mov r8,len; cmp len,3; jbe X; mov r8d,3; jmp Y;
X: test len,len; je`, with the literal's length folded at every use; ours keeps 3 in a register or uses cmova. The first
comparison loads the data pointer late, the later two share one view loaded first. The state is held in ebx and stored
at [rsp+0x58] once at 1 and once at the end.
Tried: 8 forms of Compare (4 minimum spellings, with and without an early return), a reference-returning min, and the state
as member, local, both, or returned from an inline function.
