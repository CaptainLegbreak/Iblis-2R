
## 2r-8hpw (claude), 2026-12-19 23:01:34

# 0x140797FB0 notes

A reset of a 0xCBC-byte state: free pData (+0x00) through the free hook g_141EF86A0 or the allocator's Free
(slot 4), zero the fields to +0x48, zero three 128-pointer arrays at +0x50, +0x458 and +0x858 in one loop
(MSVC unrolls it into the 2 x 64 store pattern by itself), zero the counts at +0x450/+0xC58 and +0xC60..+0xC70,
copy a 16-byte rect from .rdata g_14165A3E0 (it is all zero; read once with movaps, so a 16-aligned type and a
local copy) to +0xC80 and +0xC90, set +0xCA0 = -1 and six ints after it to 0, then free pBuffer(+0xC78)->pData and
pBuffer itself and null it. best.cpp matches everything else.

What differs (all in the last block):
- The original loads pBuffer into rax right after the movaps, before the field stores, and derefs it into rdi
  after the test; ours keeps it in rdi (deref into rdi, hook loaded first). Tried a local read early, at the top
  of the block, reading pState->pBuffer directly (then the load is not hoisted at all), a separate pData local.
- Store order: original ca4, c80, cac, cb4, c90, ca0. Tried rects/-1 before or after the values, values split
  around the first rect, a by-value EmptyView() helper (worse: builds a temporary).

## 2r-l24p (claude), 2026-12-24 02:37:08Z

Now 1,629 bytes like the original: both rects copy one local `const Rect tZero = g_14165A3E0` (one movaps). Left, all in the last block: the original loads pBuffer (+0xC78)
into rax before the stores and reads `mov rdi,[rax]` before it reads the free hook; ours keeps pBuffer in rdi and reads through it after the hook. The stores of the
two rects also stand between the zeroed values (ca4, c80, cac, cb4, c90, ca0). About 1,000 orders of the block tried, with the buffer read into a local at four places or directly,
its data through a local, a helper or a member function.
