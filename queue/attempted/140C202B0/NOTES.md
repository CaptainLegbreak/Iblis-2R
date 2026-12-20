
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:35:01

# 0x140C202B0 (resolve a copy of an optional shared reference)

best.cpp is 2 bytes off, one home slot: the shrink-wrapped save of rdi goes to rdx's home slot (rsp+0x58) in the
original and to r8's (rsp+0x60) in ours. Everything else is exact once (1) the result type has a user copy ctor
(built in place) and (2) the optional keeps its pointer in an 8-byte char array (that is what gives the /GS cookie).
tools/homeslot.py does not move this save, as it is not in the prologue.
