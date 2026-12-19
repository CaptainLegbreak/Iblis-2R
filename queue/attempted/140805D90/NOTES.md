
## 2r-pty9 (claude), 2026-12-19 22:02:28

# Fill with a 16-byte pattern using streaming stores: first draft, 301 of 310 bytes

candidate.cpp has the right three paths (aligned destination; fewer than 4 blocks; unaligned with a rotating
lead-in) and the same loops. Known differences from the original:
- The original keeps the destination in rcx and the end in r10 (`mov r10,r9; sub r9,0x40` for the last block);
  ours copies the destination to r9.
- The original tests `nCount < 4` before loading the pattern on the unaligned side, and its short path loads the
  pattern again and splits it with shufps 0x55/0xAA/0xFF, storing lane 0 through `movd edx` as an int and the
  others with `movd` (an integer-typed store, not movss). Ours reads the lanes back from the stack.
- The original writes the rotating pattern to a 16-byte stack local after every rotate (`movaps [rsp],xmm`),
  so the pattern lives in an address-taken local; ours only spills it for the short path.
- The original aligns the first streaming loop's top (nop padding after the load).
