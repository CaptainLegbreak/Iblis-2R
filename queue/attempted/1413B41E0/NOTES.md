
## 2r-8hy5 (claude), 2026-12-21 05:07:43Z

# 1413B41E0 — make_shared of a 0x70-byte object (sibling of matched 1413B49E0)

Control block as in 1413B49E0; the object's ctor is inline: vptr g_141805778, a short-string
member (pData = inline buffer, size 0, capacity 0x800000000000000F, terminator stored
through pData), two zeroed pairs at obj+0x38 / obj+0x50 constructed first, then body
stores to +0x30, +0x48 (int), +0x4C (bool), +0x68 (int), +0x60. That gets the tail store
order right. Left (192 vs 195): the original copies the block pointer to rcx and does
every store through rcx in member order (header counts, rep vptr, object vptr, string),
ours interleaves them and keeps rax. Tried the vptr in the init list, init-list string,
explicit null check. Probably needs the object as a real polymorphic class.
