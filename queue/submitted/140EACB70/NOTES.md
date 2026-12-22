# 140EACB70 (two-lane a / b): size equal (329), 2 instructions differ. Best state of the strided-kernel family 0x140EABB50..0x140EAED40

Same variadic trick as work/140EAD330/NOTES.md. The three things listed there as "left" are now solved; one operand order remains.

What fixed what (each checked by compiling thousands of spellings):
- **pA / pB registers**: the inlined Body lists pB before pA.
- **Packed loop and tail schedule**: load both sides into named `const F4` values from `*(const __m128*)p` (not `_mm_loadu_ps`), advance the
  pointers, then divide through a `const F4&` operator and store at `pDst - 16`.
- **`mov eax, dstStride; imul eax, i`** (stride first, destination only): the destination view keeps its stride as a 64-bit member and
  multiplies `(unsigned int)s * i`.
- **xmm1 / xmm2 lanes**: `_mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b)))` per lane.
- **`[ptr + off + 4j]` in the later lanes**: an unsigned lane index with the address written out per lane; `do ... while (++j < 2)` gives it for
  all three pointers at once.

Left: lane 0 of the divisor is `[rbx + r8]` in the original and `[r8 + rbx]` here (true of pB in every multi-lane kernel of the family; pA and
pDst are offset first in lane 0). In the two-lane kernels the destination's second lane is offset first as well. The only thing seen to turn lane 0 around is
a surviving earlier use of `pB + ob` as a pointer value (a prefetch does it). Not that: argument order (all orders), by-reference or by-value
parameters, struct copies of the vector, volatile or barrier between the loads, reversed or pointer-driven lane loops, null checks, __assume, C++17, fp:fast.

One-lane kernels (140EACA50 and the like, 288): size equal, one swapped pair left. Both reads volatile keeps `movss xmm0, [b]; movss xmm1, [a]` apart
and stops the unrolling. Left: the original tests aStride first and still gives it r8d; here the first one tested gets esi.

Two-lane source:
```cpp
#include <xmmintrin.h>

void sub_0000000140EAFAB0(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAFAB0
void sub_0000000140EAFB20(const char* pVector, const char* pScalar, char* pDst, char* pEnd);   // 0x0000000140EAFB20

static __forceinline float OpV(float a, float b) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a), _mm_set_ss(b))); }
template<class C, class F> struct View5 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + (unsigned int)s * i); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return At(i)[j]; } };
template<class C, class F> struct View6 { C* p; unsigned long long s; __forceinline F* At(unsigned int i) const { return (F*)(p + i * (unsigned int)s); } __forceinline F& Lane(unsigned int i, unsigned int j) const { return *(F*)(p + (unsigned int)s * i + j * 4); } };
struct F4 { __m128 v; __forceinline F4() {} __forceinline F4(__m128 x) : v(x) {} __forceinline F4 operator/(const F4& o) const { return F4(_mm_div_ps(v, o.v)); } };
static __forceinline void Loop(const char* pB, unsigned int nBStride, unsigned int nCount, View5<char, float> td, const char* pA, unsigned int nAStride)
{
    for (unsigned int i = 0; i < nCount; ++i) { const unsigned int oa = nAStride * i; const unsigned int ob = i * nBStride; unsigned int j = 0; do { td.At(i)[j] = OpS3(((const float*)(pA + oa))[j], *(const float*)(pB + ob + j * 4)); } while (++j < 2); }
}
static __forceinline void Body(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pB, unsigned int nBStride, const char* pA, unsigned int nAStride)
{
    char* pEnd = pDst + nDstStride * nCount;
    const bool bPackedA = nAStride == 8;
    const bool bPackedB = nBStride == 8;
    if (nDstStride == 8 && (bPackedA | bPackedB))
    {
        if (bPackedA & bPackedB)
        {
            char* pLast = pEnd - 16;
            for (; pDst <= pLast; ) { const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); pDst += 16; pA += 16; pB += 16; const F4 v = a / b; _mm_storeu_ps((float*)pDst - 4, v.v); }
            const F4 a(*(const __m128*)pA); const F4 b(*(const __m128*)pB); const int n = (int)((float*)pEnd - (float*)pDst); const F4 f = a / b; const __m128 v = f.v; switch (n)
            {
            case 3: _mm_store_ss((float*)pDst + 2, _mm_shuffle_ps(v, v, 0xAA));
            case 2: _mm_store_ss((float*)pDst + 1, _mm_shuffle_ps(v, v, 0x55));
            case 1: _mm_store_ss((float*)pDst, v);
            }
        }
        else if (nAStride != 8)
            sub_0000000140EAFAB0(pB, pA, pDst, pEnd);
        else
            sub_0000000140EAFB20(pA, pB, pDst, pEnd);
        return;
    }
    View5<char, float> td = { pDst, nDstStride }; Loop(pB, nBStride, nCount, td, pA, nAStride);
}

// 0x0000000140EACB70
void sub_0000000140EACB70(char* pDst, unsigned int nDstStride, unsigned int nCount, const char* pA, unsigned int nAStride,
                          const char* pB, unsigned int nBStride, ...)
{
    Body(pDst, nDstStride, nCount, pB, nBStride, pA, nAStride);
}
```

One-lane scalar loop and Body order:
```cpp
static __forceinline void Loop(const char* pA, unsigned int nAStride, const char* pB, unsigned int nBStride, View5<char, float> td, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i) { const float y = *(const volatile float*)(pB + i * nBStride); const float x = *(const volatile float*)(pA + i * nAStride); *td.At(i) = x / y; }
}
static __forceinline void Body(char* pDst, unsigned int nAStride, unsigned int nDstStride, const char* pB, unsigned int nCount, unsigned int nBStride, const char* pA)
```
