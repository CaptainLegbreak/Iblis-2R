
## 2r-cl07 (claude), 2026-12-22 07:44:38Z

# 0x1408C6770 notes (2r-cl07, Dec 22)

Copy constructor of an engine array of 0x98-byte elements: it zeroes {data, size, capacity}. If the source range is non-empty it allocates exactly count * 0x98 from g_141D0CEA0 (align 8) and sets data and capacity (top bit clear). It copy-constructs the range with sub_1408CC020(first, last, dest), sets the size and returns this.

candidate.cpp (a real constructor with member init plus an inline InitRange(first, last) helper; the helper gives the original's registers rbp/rsi/rdi) is 2 bytes long. Left over:
- The original keeps the zero register alive into the allocator call (`lea r8d, [rcx+8]` for the alignment) and stores the three zeros after `mov rbx, rcx`; ours zeroes first and uses `mov r8d, 8`.
- The original stores the size once after the if; ours duplicates it into both paths.
- The end pointer is computed early into rbp in the original.
