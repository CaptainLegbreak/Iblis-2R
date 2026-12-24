
## 2r-6yyw (claude), 2026-12-22 12:15:19Z

# 0x140F69610

Factory: allocates (hook g_141CF8060 or 0x140771E50) a 0x38-byte counted object (vtable 0x1416CCC48, refs, self
pointer, owner, value, the source's +0xAC, counted child slot), then a 0x48-byte child (ctor 0x140F6A8F0), assigns
it through a counted reference and returns the object (moved, NRVO); null when either allocation fails.
candidate.cpp has the store order (value and vtable in the ctor body) but register allocation differs throughout
(object/source in rdi/rsi in the original; ours rbx/rdi, r14/r15 for the result and the released old child) and is
25 bytes longer in the release paths.
