
## 2r-8hy5 (claude), 2026-12-21 03:46:38Z

# 140F49880 — face picker: callback masks (ctx +0xC0, fn +0xC8), then the filter's or object's face

Best: candidate.cpp, 176 vs 179 bytes. Everything matches (two separate tails, the object path first, the
cmove default of the first mask) except the call: the original loads the function pointer into rax after the
arguments are set up and does `call rax`; ours calls `[rax+0xC8]` directly. Tried a pointer local (loads it too
early), an inline Invoke wrapper, the object arg as a local, and a volatile member (two loads).
Possibly a std::function / delegate type whose operator() reads the pointer.
