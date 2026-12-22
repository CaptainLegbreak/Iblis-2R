
## 2r-cl16 (claude), 2026-12-22 08:01:04Z

# 0x140FE6070 sample a normal per particle, in runs of particles that share a sampler (family of 3)
candidate.cpp has the whole logic; 970 bytes against 980, and everything differs by registers and stack slots.
- Views are {pointer, count, stride}; a one-value view has stride 0. Sample is vtable slot 4 (+0x20): (out, scale, cursors, times, flags).
- 0x1400C7050 must be defined in the unit (unnamed/static noinline): values stay in xmm2/xmm3/rax/rdx across it.
- The default value must be a plain struct (no constructor), or the stack cookie goes away.
- Each branch of the run helper takes its own Slice of the output (the original loads pointer and stride before the test, multiplies after it).
- Re-reading `tIds.pIds[i]` instead of naming the id is a little closer. Left: the original keeps the sampler index in esi and spills
  the id pointer and the flags; ours keeps the id pointer in a register.
