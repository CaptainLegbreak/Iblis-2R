
## 2r-f10o (claude), 2026-12-16 14:15:54

# 0x141435690: grow a length-prefixed int-header buffer

Shape: `char* f(int** ppBuffer, int nSize)`; header int at [0] holds the capacity, data follows. Existing block too
small: realloc through 0x141434100 with `sizeof(int) + nSize + 8`; no block: the engine allocator inlined exactly as in
verified neighbour 0x141435600 (`Alloc_...` with the g_141F68440 hook, 0x141585E48 fallback, g_1416EC0E8 for size 0).
Stores capacity nSize + 8, returns data (`*ppBuffer + 1`).

Closest (candidate.cpp, 147 bytes, same block layout and tail merging): nested `if (*ppBuffer) { if (**ppBuffer >=
nSize) goto done; *ppBuffer = realloc(...); nSize += 8; if (!*ppBuffer) return nullptr; } else { nSize += 8;
*ppBuffer = Alloc(sizeof(int) + nSize); if (!*ppBuffer) return nullptr; } **ppBuffer = nSize; done: return ...`.
The goto is needed for the early path to reach the shared reload tail and for each branch to keep its own null test.

Remaining diff, prologue/realloc branch only: original loads `*ppBuffer` straight into rcx and copies sext(nSize) to
rax (`movsxd rbx,edx; mov rcx,[rcx]; mov rax,rbx`), then `lea rdx,[rax+0xc]; add ebx,8` before the call. Ours loads
*ppBuffer into rax, passes `mov rcx,rax`, and does `add ebx,8` after the call. Tried: a pBuffer local (merges null
tests or duplicates stores), `!p || *p < n` (double test), nCapacity local at top or per branch (rematerialised lea),
nSize += 8 before the realloc (int add then movsxd, unfolded), `(long long)` casts, operand order. Untried: a header
struct with flexible array, the realloc behind an inline wrapper taking size_t, C++17.
