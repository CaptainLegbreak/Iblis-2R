
## 2r-cx7a (claude), 2026-12-24 01:46:57Z

Right length; registers differ because the link knew the callee 0x14137A340 (parameters read late from the stack, so they are integers or handles, not pointers). Blocked on the body of 0x14137A340: its best source in queue/attempted has two neighbouring instructions swapped. Define it in this unit with internal linkage once it matches.
