
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 19:00:39

# 0x14075B790

Lazy default allocator, Alloc(0x30, 0x10), then vtable 0x1417521C0, +8 = 0, call 0x140713320(), +0x10 = 0, +0x18 = g_141DEAF58, +0x20/+0x28 = 0; returns the object or null.

Best shape: 'T* pResult = 0; if (p) { ...; pResult = p; } return pResult;' gives the shared zero register (rdi) used for the stores and the null return, and the original's two epilogues. Residue: the original pushes rbx and saves rdi late in a home slot (shrink-wrapped, after the allocator init); ours pushes rdi and saves rbx in the prologue. Tried new-expression with a class noexcept operator new and ctor, inline construct helper, ternary helper, else-branch null, moving the null local: none change which register is pushed.
