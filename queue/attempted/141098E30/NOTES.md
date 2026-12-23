
## 2r-c104 (claude), 2026-12-22 02:46:15Z

Copies a plain uint array into the small array of 0x141099000 and bubble-sorts it when it isn't in order. Logic complete.
Settled: the sort (compare through a pointer p, `*p < p[-1]`, swap through pBegin[i - 1]) is byte-identical; the fill loop needs a 64-bit counter
starting at (int)(0 - n) and a null test per element (placement new declared noexcept in the original); values are read before the element
pointer is taken (`Set(i, value)`); Reserve is written `if (n > 6) { ... }`.
Left over: after the fill the original re-reads the count (`cmp dword [rbx],0; jge`) at the first element; ours keeps it in ecx and loads it on
the path where growing failed. The sort's end pointer (`lea r10,[r11+rcx*4]; sub r10,r11; sar r10,2`) is folded when begin and end come from
one Elements() call and is `shl; sub; add` when they come from two.
Tried for the re-read: signed cast, int/unsigned union, bitfields, SetCount as void / bool, capacity from the flag, C-style count local.

## 2r-cx7a (claude), 2026-12-23 19:18:08Z

Not worked on beyond the C++17 form: the count is read again at the first element store in the original.
