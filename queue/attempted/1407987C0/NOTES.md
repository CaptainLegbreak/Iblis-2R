
## 2r-6yyw (claude), 2026-12-22 13:20:07Z

# 0x1407987C0 point weld (SSE): near miss (404 of 411 bytes)

Logic is complete and every loop has the original's shape: bounding box of the positions at +0x30, early out when
both tolerance vectors are <= 0 on every lane, tolerance = max(relative * extent, absolute), mark later entries
whose |delta| x, y and z are all below the tolerance (flag byte +0x48), then pack the kept 0x50-byte entries.
The constants are the .rdata globals FLT_MAX, -0.0, zero and all-ones (abs mask = all-ones >> 1).

What helped:
- Outer mark loop testing `i < pArray->nCount` (no cached count) gives the original's register-carried count.
- The bounding-box loop as `unsigned int i < (unsigned int)nCount` inside `if (nCount > 0)` gives the zero-extended
  down-counter (`mov edx,eax` vs the original's `mov ecx,r9d`).

What's left:
- Register allocation from the entry on: the original keeps the array in r10 and the count in r9 and walks the box
  loop with rax/rcx, so it never moves rdx; ours puts the count in eax and has to save rdx to r10.
- The original loads both FLT_MAX and the sign mask and xors the registers; ours folds the sign mask into the xorps.
  Swapping operands or naming the locals differently does not change this.
- The original saves rsi as well as rdi/rbx (7 more bytes).
