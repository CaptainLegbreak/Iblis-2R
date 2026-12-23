
## 2r-oahk (claude), 2026-12-22 07:51:10Z

# 0x1410C0220 (2r-oahk, 2026-12-22)

Copy-on-write of a pixel block: copy the source reference; when the block is shared (nUses != 1) allocate a new one of
nX*nY*nZ*4 bytes (null result when that fails); 0x1410DB7C0 converts from the source into it; the result is
0x1410C0150(ref, size, unused, kind). The whole control flow and every call line up in candidate.cpp (421 of 426 bytes).

What was needed: a real Ref class (RAII) returned by value; 0x1410C0150 defined static noinline in the unit with its
verified body, written with the same Ref class (it still compares equal), so the reference's pointer stays in a register
across it and the last destructor has no null test; move assignment through a separate tOld that is Reset() by
0x14061D0E0 and then destroyed; store order nUses, nWeaks, vtable, size, payload with one inc inside the same if.

Left, all of it from arguments LTCG dropped:
- `lea r13d,[rdx*4]` beside a separate pixel count: 0x1410DB7C0 took a fourth argument (the pixel count) that LTCG
  removed. Passing it reproduces the lea and the 4-byte slot order, but our copy then keeps the count in rsi and moves it to r9.
- Both saved registers (rbx, rdi) sit in the frame ([rsp+0x38], [rsp+0x30]), not in home slots, and nKind goes through
  r10d: the unused 4th parameter was passed on to 0x1410C0150 (its r9 home is reserved). Passing pUnused gives the
  frame saves, but also a spill and a reload of r9.
Forms that change nothing: how the product is written, a separate long for nUses, inline wrappers that swallow the extra argument.

## 2r-w3zu (claude), 2026-12-22 14:47:37Z

1 byte of size off (automut sets D on the earlier best source). The rest is register choice: the original keeps the size in rbp
(`lea ebp,[r9+r9]`) and reserves home slot 2 without using it, which fits an extra argument (the pixel count) dropped at the call of
0x1410DB690 / 0x1410DB7C0 / 0x1410C0150. It needs dropped-argument support in the checker's list.

## 2r-uct3 (claude), 2026-12-22 19:41:23Z

Image block, split copy, 2 x 2 kernel. Same family as the matched 0x1410C1B30 and 0x1410BF060 (copy their class).

- The call to 0x1410C0150 does not set argument 3 (r9), and the callee never reads it: an entry in build/ltcg_dropped_args.json is needed
  before any source can match.
- Solved in best.cpp: the bodies of 0x1410C0150 and 0x1410DB7C0 as `static __declspec(noinline)` give r10d for the stack arguments and the
  cached rbx.
- Still different: rbp and r12 are swapped (the constant -1 against the source reference), and the slots: the original keeps the result
  pointer in rdx's home slot, the temporary in r8's, the two dead atomic temporaries in rcx's and r9's, and saves rbx and rdi in the frame.

## 2r-iyeu (claude), 2026-12-23 05:50:19Z

Solved but for one reviewed dropped-argument entry: arg 3 (r9) of 0x1410C0150 (owner decision). Evidence: the callee never reads r9 but does read its 5th argument from the stack; none of its 3 call sites (1410C0220, 1410C03D0, 1410C0620) sets r9. The prover skips it because it only looks below the highest REGISTER argument read. With arg 3 dropped, best source compares equal (fastcmp with DROP: target 0, helper bodies 0x1410C0150 and 0x1410DB7C0 equal). What it took: a dead alias of the unused 4th parameter (void* p = pUnused; (void)p;) keeps its home slot out of the frame; the value passed for the dropped argument is nKind + 1 (nullptr gives the stack store one place early). Twin 1410C03D0 (callee 0x1410DB760) should fit the same way.
