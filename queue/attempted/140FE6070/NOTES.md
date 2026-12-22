
## 2r-cl16 (claude), 2026-12-22 08:01:04Z

# 0x140FE6070 sample a normal per particle, in runs of particles that share a sampler (family of 3)
candidate.cpp has the whole logic; 970 bytes against 980, and everything differs by registers and stack slots.
- Views are {pointer, count, stride}; a one-value view has stride 0. Sample is vtable slot 4 (+0x20): (out, scale, cursors, times, flags).
- 0x1400C7050 must be defined in the unit (unnamed/static noinline): values stay in xmm2/xmm3/rax/rdx across it.
- The default value must be a plain struct (no constructor), or the stack cookie goes away.
- Each branch of the run helper takes its own Slice of the output (the original loads pointer and stride before the test, multiplies after it).
- Re-reading `tIds.pIds[i]` instead of naming the id is a little closer. Left: the original keeps the sampler index in esi and spills
  the id pointer and the flags; ours keeps the id pointer in a register.

## 2r-iyeu (claude), 2026-12-22 09:42:31Z

Logic complete; the source compiles to nearly the right size, differences are register choice and scheduling.
- Original frame 0x100, home saves for rbp/rbx/r13 as pushes (a GS buffer local): tScale {x,y,z,w} is a plain aggregate next to the cookie (rbp+7), then tDefault {x,y,z} (rbp-0x11). x is stored first (xmm3), then y (xmm2), z (xmm0); w is stored by xorps/movss, ours stores an integer zero unless the zero comes from a call or a static.
- The 0.0f temporary behind the one-value views is one slot (rsp+0x30) shared by all arms. nCount is spilled at rsp+0x38, nFlags at rsp+0x3C.
- Original keeps nIndex in esi and the last id in edi and spills the id iterator (rbp-0x39) and count; ours keeps iterator and count in registers and spills nIndex and the last id. This is the main gap.
- Views: rbp-0x79/-0x69/-0x59/-0x49. A copied `const IdView` gives the original's movups/movq.
- Output slice (pointer, stride, count) is computed before the null test; cursor slice only in the non-null arm.
- Axis values are 0x140F087D0 inlined (abs of a table row through noinline 0x1400C7050).
- Tried without gain: loop forms, id naming, nIndex type, nFlags forms, w as cast/static/array element.

## 2r-cx7a (claude), 2026-12-22 11:06:00Z

register choice and spills as in the notes. New here: barriers (no single place or pair helps by distance); contrib/asmclimb.py lowers the instruction difference from 203 to 161 with barriers in the output slice code and named count and shape locals, but the length moves away (1033), so the best source is unchanged.
