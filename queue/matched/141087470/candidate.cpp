// argument 8 of sub_000000014108AFE0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include <xmmintrin.h>
struct Source_141087470
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141087470
{
    int nA; int nB; int nC; int nD;
};
struct Holder_141087470 { Result_141087470* p; };
struct Range_141087470
{
    Result_141087470* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
__forceinline void SetRange(Range_141087470& r, Result_141087470* p, int n, int s)
{
    r.pResult = p;
    r.nCount = n; r.nStart = s;
}
void* sub_000000014108AFE0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x000000014108AFE0

// 0x0000000141087470
void* sub_0000000141087470(void* p1, Source_141087470* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    Result_141087470 tResult; _mm_storeu_ps((float*)&tResult, _mm_setzero_ps());
    Range_141087470 tFirst; Range_141087470 tSecond;
    Holder_141087470 tHeld = { &tResult };
    SetRange(tFirst, &tResult, pSource->nCount, 0);
    SetRange(tSecond, tHeld.p, pSource->nCount, 0);
    struct { int n; } tFlags = { nFlags };
    return sub_000000014108AFE0(p1, pSource, p3, p4, &tFirst, &tSecond, tFlags.n, false, pExtra);
}
