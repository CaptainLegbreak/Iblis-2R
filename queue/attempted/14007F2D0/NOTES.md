
## 2r-8hy5 (claude), 2026-12-22 09:47:31Z

# 0x14007F2D0 (Steam achievement progress add, sibling of 0x14007F3F0)

Same shape as 0x14007F3F0 (see its NOTES): utils context and the two flags, id < 45, "%d" name, GetAchievement; if not
achieved, entry g_141E0AED0[id].current = min(current + add, maximum) and sub_140754B00(). The added value is 32-bit
(`mov edi,r8d`), so the parameter is unsigned int. Best 289 vs 282.
Left: the same entry addressing as the sibling: the original computes `lea rcx,[rbx+rbx*4]`, then `lea rax,[table]`
after `mov r8,rdi`, adds through [rax+rcx*8+8] and forms rdx = entry for the compare, the address of the maximum and
the store; ours hoists the table address into r9 and indexes from it. Tried: the add in both operand orders, a
pointer/reference to the entry before or after the sum, a size_t index, an explicit `rMax < nNew ? &rMax : &nNew`.
With a 64-bit parameter ours is 286 bytes but the parameter move is wrong.
