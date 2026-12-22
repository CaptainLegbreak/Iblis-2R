
## 2r-uct3 (claude), 2026-12-22 03:35:37Z

# 0x14100B880 — fill a Vec3 array from a strided stream of object ids (run-length by id)

Best source: candidate.cpp (logic written out; 348 vs 324 bytes).

- Args: rcx = output (Vec3* at +0), rdx = id stream {data +0, count +8, stride +0xC}, r8 = context
  (+0x98 -> +0x10 -> manager; manager+0x1D8 = 512-entry pages, id>>9 / id&0x1FF, null slot -> null).
- Default value g_141D38150 (12 bytes); index sentinel compared against g_141D38140 (the same global 0x140056FE0 copies).
- For each id different from the previous one: if the run start is not the sentinel, write the current value into
  [start..i] (inclusive, unsigned); then value = *(*slot)->+0x58; start = i. After the loop, if start < count:
  out[start] = value, then a forward overlapping `rep movsd` propagates it to the end.
- Original: heavy shrink-wrapping (r12/r14/r15 saved into a 0x18 local area, rbx/rbp into home slots only inside the
  loop), stream fields and the sentinel hoisted into registers, `rep movsd` for the tail fill. Ours reloads the
  stream fields (aliasing with the output stores) unless copied to locals, and saves registers in the prologue.
- Family: shrink-wrapped saves. Hand back.
