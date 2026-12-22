
## 2r-m19c (claude), 2026-12-22 12:18:46Z

# Same size (443), 8 bytes: the entries' start is in rcx in the original and in r10 here

Ported from 0x1405BCF90 / 0x1405C18C0. The visitor gets a {component pointer, key} pair. The not-found end of the search reads
the table's entry pointer again (`mov rax, [r14+10h]`) with the count copied to rcx first; a `_ReadWriteBarrier()` between the
count and the pointer gives exactly those instructions. What is left is the first read of the pointer, rcx in the original.
Tried: every form of the span, end and count, the loop's forms, automatic mutations to depth 2.
