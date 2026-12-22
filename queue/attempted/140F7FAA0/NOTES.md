
## 2r-fr7q (claude), 2026-12-22 05:57:46Z

# 0x140F7FAA0 (2r-fr7q, Dec 22)
Head of 7 open 168-byte name getters (same shape): returns the type name as a shared wide string ("DoubleCurve"):
`SharedString r; r = SharedString(L"...", length-by-loop); return r;` with the move assignment as a swap plus
0x14061D0E0(&tmp, nullptr), then the temporary's inline release (refcount, Destroy(0), free hook g_141DE7278 or
0x1407E3030). The (text, length) constructor is 0x1407FC850 (open, attempted).
Best 169/168 with a named temporary. Left: the original keeps the result in rdi and counts the length in ecx (ours
rbx/eax), and its swap reads the result's pointer first and writes the temporary first.
