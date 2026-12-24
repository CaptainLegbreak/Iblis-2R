
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:09:22Z

# 0x140E979B0 (2r-l7c7, 2026-12-21)

LSD radix sort of 8-byte items {uint key, uint value} by key, 3 passes of 11/11/10 bits, result in pTemp: count = (end-begin) as unsigned (return when 0); 64-byte aligned histogram {int[2][0x8C0], int[0x400]} (0x5600 bytes, memset); one counting loop; exclusive prefix sums (passes 0-1 as a 2-iteration loop indexing rows by 0x8C0, then the 10-bit table); scatter begin->temp (bits 0-10), temp->begin (11-21), begin->temp (22-31). candidate.cpp has this logic.

Left (511 vs 537): code shape, not logic. The original keeps the loops indexed by a sign-extended int counter (`movsxd rax, edx; inc edx; ... cmp edx, ebx; jb`), unrolls each prefix-sum loop by 4 with a pointer (0x200 and 0x100 trips) and saves rbx/rsi/rdi in the home area. Ours strength-reduces the counting and scatter loops to pointers with a down-counter, unrolls the scans by 2, and pushes rsi/rdi. Next to try: the scan as an inline helper over (int*, count), and items read through a reference in the scatter loops.
