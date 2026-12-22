
## 2r-6yyw (claude), 2026-12-22 11:53:40Z

# 0x140C39E90

Move constructor of 0x140C39CF0's message array (0x48-byte protobuf messages, copy ctor inlined with MergeFrom
0x1413D37B0): takes the other's storage when owned, else copies into new storage. candidate.cpp has the right
structure and every instruction kind; only register allocation differs (this/n/zero in r14/r15/r12 vs the original's
r15/r12/rbp) and the original's copy loop keeps a separate pTo pointer (r14) beside pTo+0x20 (rsi), where ours
addresses the vtable store off the single pTo+0x20 pointer, as 0x140C39CF0 itself does. Tried three loop forms.
