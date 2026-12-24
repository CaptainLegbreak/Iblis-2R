
## 2r-c104 (claude), 2026-12-21 23:05:01Z

Closest source: 111/111 instructions; only register names (and one lea/mov order) differ.
Expand(entries {key,index}, u16 out, nCount): six 16-bit offsets per entry, SSE path when the destination is 16-aligned.
Decisive for the shape:
- max as a macro (double evaluation gives `cmp reg,[mem]; cmovbe reg,[mem]`) with the three pair maxima in locals, last pair first.
- `pLast` must be the first-defined variable that is modified inside the if (`pLast -= 24`) and `pEnd` its copy; with pEnd first the copy folds and the function loses 4 instructions.
- the scalar tail reads `(pEntry++)->nIndex` (else the load is repeated from memory).
- vB computed after v0/v1.
Left over: original does `lea rdi,..; mov r11,rdi` (ours lea r11; mov rdi,r11), keeps the offsets pointer in r9 and the max in r10 (ours swapped) with `lea eax,[r10-7FFFh]`, and v1/v3 in xmm3/xmm4 (ours swapped).
Tried without effect: loop statement orders, output temporaries, casts of pLast to other pointer types, forced-inline helper holding the SSE path, reusing max locals.
