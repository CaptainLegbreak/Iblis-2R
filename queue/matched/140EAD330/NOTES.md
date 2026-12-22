# 140EAD330 (a < b masks on four floats): size now equal (323), 30 instructions differ. Lever for the whole 0x140EABB50..0x140EAED40 family

**Declare the kernel variadic** (`..., unsigned int nBStride, ...)`, non-original): the four home slots are then reserved, so every callee-saved
register is pushed, there is no 0x20 frame and both helper calls become tail calls, as in the original. This removes the old blocker
(push versus home-slot prologue). Compiler switches, PGO (trained or not) and LTCG with known callers do not give that prologue.

What else is settled:
- The variadic function forwards to a `static __forceinline Body(...)`; that loads the stack parameters into registers at entry as the original does.
- Helper choice: `else if (nAStride != N) Helper(pB, pA, ...); else Helper(pA, pB, ...);` gives the original's `je`.
- Lanes: `for (int j = 0; j < 4; ++j) d[j] = _mm_cvtss_f32(_mm_cmplt_ss(_mm_set_ss(a[j]), _mm_set_ss(b[j])));` gives the original's loads and
  registers (xmm2 for lane 0, xmm0 after). In the one-lane kernels the two loads stay apart (volatile reads reproduce it).
- Packed loop on `*(const __m128*)p` (foldable), not `_mm_loadu_ps`; the four-lane one counts down: an index loop over
  `((pLast - pDst) >> 4) + 1` does it, a pointer loop never does. In the one-lane kernel advance pDst first (`pDst += 16; ... store(pDst - 16)`).

Left: (1) pA and pDst swap r11/rbx (one-lane: the count should move to ebx and nAStride take r8d); (2) the destination offset is
`stride * i` (`mov eax, stride; imul eax, i`), ours always `i * stride`; (3) lanes 1..3 address `[ptr + off + 4j]`, ours `[off + ptr + 4j]`.
None moved with: parameter order (13 orders), by-reference parameters (all 128 mixes), nesting depth, integer types, operand order in
the source, increment placement, C++17, eh:sc, fp:fast, lang:c. All three look like one cause: the order in which the symbols are created.

Best source so far:
```cpp
#include <xmmintrin.h>

void sub_0000000140EB0180(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB0180
void sub_0000000140EB01B0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EB01B0

struct V4 { float f[4]; };
static __forceinline V4 Lt(const V4& a, const V4& b) { V4 r; for (int j = 0; j < 4; ++j) r.f[j] = _mm_cvtss_f32(_mm_cmplt_ss(_mm_set_ss(a.f[j]), _mm_set_ss(b.f[j]))); return r; }
static __forceinline void LtTo(V4& r, const V4& a, const V4& b) { for (int j = 0; j < 4; ++j) r.f[j] = _mm_cvtss_f32(_mm_cmplt_ss(_mm_set_ss(a.f[j]), _mm_set_ss(b.f[j]))); }
static __forceinline void Body(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride, const char* pB, unsigned int nBStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 16;
    const bool bPackedB = nBStride == 16;
    if (nDstStride == 16 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16; if (pDst <= pLast) { unsigned long long n = (unsigned long long)(pLast - pDst); for (unsigned long long k = 0; k <= n; k += 16) *(__m128*)(pDst + k) = _mm_cmplt_ps(*(const __m128*)(pA + k), *(const __m128*)(pB + k)); }
        }
        else if (nAStride != 16)
            sub_0000000140EB0180(pB, pA, pDst, pEnd);
        else
            sub_0000000140EB01B0(pA, pB, pDst, pEnd);
        return;
    }
    for (unsigned int i = 0; i < nCount; ++i)
    { for (int j = 0; j < 4; ++j) ((float*)(pDst + i * nDstStride))[j] = _mm_cvtss_f32(_mm_cmplt_ss(_mm_set_ss(((const float*)(pA + i * nAStride))[j]), _mm_set_ss(((const float*)(pB + i * nBStride))[j]))); }
}

// 0x0000000140EAD330
void sub_0000000140EAD330(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pA, nAStride, pB, nBStride);
}
```

## Later (2r-9ydx): 27 instructions left, still 323 bytes with the loop alignment
- Packed loop solved but for one copy: `n = (unsigned long long)(pLast - p) >> 4; for (k = 0; k <= n; ++k) ((__m128*)p)[k] = op(((const __m128*)a)[k], ...)`
  gives `sub; shr 4; inc; ...; sub n, 1; jne` with pB as the base, as the original. The original also copies pDst (`mov rcx, rbx`) for the loop, which
  goes with pDst sitting in rbx and pA in r11; ours has them swapped. Keeping pDst alive after the loop (dead uses, __assume, barriers) does nothing.
- The scalar operator taking its floats by const reference (`float O(const float& a, const float& b)`) turns some lane addresses into `[ptr + off + 4j]`.
- A flat variadic function with three small inline helpers (packed, mixed, scalar) compiles the same as the forwarded one.
- Defining the helpers as `static __declspec(noinline)` changes nothing here.
