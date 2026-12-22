
## 2r-6yyw (claude), 2026-12-22 18:47:41Z

# 0x140FC2FC0 (2r-6yyw)

Copies a stream of 2-float elements: takes a counted reference to source->pOwner->+0x1C8
(the ref type of 0x140F9A700, freed through the g_0000000141DE7278 hook), asks
source->vfunc[1]() for a converter and, when there is one, calls its slot 5 with two
{data, count, stride} descriptors (count from the destination), the 4th and the stacked
5th argument; when there is none or it returns false, copies count elements itself
(memcpy when both strides are 8, otherwise a strided loop), then drops the reference.

candidate.cpp is 416/404. Differences:
- the original takes the reference as construct-a-temporary (lock inc), copy it (lock
  inc), destroy the temporary (lock xadd -1 with the destroy check), and keeps it in rbx
  with the null-owner path setting rbx = 0 out of line; ours (default Ref, then
  `tRef = Ref(p)`) gives the same incs but a different null path;
- the original saves rbx/rbp in home slots 8 and 0x18 only and pushes rsi, rdi, r12,
  r14, r15, so its stacked argument is at rsp+0xA0; ours uses all four home slots;
- the element copy is two movss loads then two movss stores; a Vec2 struct copy gives
  one movsd, and copying the floats through locals unrolls the loop (620 bytes).
