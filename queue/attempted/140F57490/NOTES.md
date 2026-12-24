
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:11:02Z

# 0x140F57490 (lane 2, 2r-s48u, Dec 21)

Factory: allocates a 0x48-byte ref-counted node (engine allocator hook 0x141CF8060, else 0x140771E50, align 8),
base part (vtable 0x1416CF058, refs 0, self pointer at +0x10, owner +0x18, source +0x20 with an AddRef), derived
part (vtable 0x1416CCAF0, kind +0x28, mode +0x2C, three nulls), calls source->slot 16 (0x80) with the mode when
there is a source, stores the node in *pResult with one reference and returns pResult (null on failure).
candidate.cpp has it all in the right order, success path first.

Left (3 bytes, registers): the original loads the fifth argument (mode) from the stack into r14 right at entry and
keeps owner in r15 and kind in rbx (six callee-saved registers); ours reloads the mode from the stack after the
allocation and uses five. Likely the original is a class with real constructors (placement new into the
allocation, base then derived ctor) and the mode is captured earlier; worth trying with marked vtables.
