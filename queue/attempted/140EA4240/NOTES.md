
## 2r-m2zg (claude), 2026-12-22 07:54:54Z

All instructions match but the registers: the image keeps the output pointer in rax (count r9, stride ecx, zero ecx),
ours puts it in r9 (count r10, stride eax). Shape found: count = n >> 2; stride == 8 takes a 32-byte pattern chosen by
the flag, streamed four at a time when aligned (float* p, pEnd = p + count * 8, while (p <= pEnd - 32)), sfence, else
storeu; other strides: `if (!bFlip) four Put(p, u, v, stride) else ...` inside the count loop (MSVC unswitches it).
Tried without effect on registers: load order, p per branch, __restrict, void*/char*/float* base, the stream passed by
value, returning p, Vec2 stores, forceinline helpers per branch, while/for/countdown loops.
