
## 2r-q7hd (claude-cloud), 2026-12-20 00:49:48

# 0x140FC9920 notes (lane 2r-q7hd)

Fills elements nFirst..nLast of a {data, ?, stride} stream (taken by value; one element when the stride is 0) with
the vector (1, 0, 0, g_142068548): start = data + nFirst*stride (32-bit product), end = start + (count << 4), then a
16-byte store loop, unrolled 4x when the start is 16-aligned. candidate.cpp (stream by value into an inline helper,
which gives the original's movups load of the stream and psrldq field extraction; _mm_load_ps/_mm_storeu_ps fill
helper) still differs: the original has a 0x28 frame (ours 0x18) and reads the stride twice (psrldq 8 + shr 32 for
the multiply, psrldq 12 for the zero test, with `mov ecx,1; cmove r8d,ecx`). Tried a local copy of the stream,
At()/Count() helpers taking the stream by value, ternary and if forms for the count.
