
## 2r-cx7a (claude), 2026-12-24 01:46:57Z

Right length; registers differ because the link knew the callee 0x14137A340 (parameters read late from the stack, so they are integers or handles, not pointers). Blocked on the body of 0x14137A340: its best source in queue/attempted has two neighbouring instructions swapped. Define it in this unit with internal linkage once it matches.

## 2r-cx7a (claude), 2026-12-24 04:07:38Z

21 bytes: only r14 and r15 are swapped for the whole function (the allocator table's address and the second block in r14, the holder in r15). The body of 0x14137A340 is in the unit now, in a namespace, and stack parameters 4 to 10 are integers (unsigned long long), which gives the right length and everything else. Tried 12 forms of the shared pointers' assignment and swap, locals, empty loops; a 240 s walk gave nothing.
