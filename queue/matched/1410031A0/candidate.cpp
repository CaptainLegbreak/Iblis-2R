// argument 8 of sub_0000000141006D10 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include <xmmintrin.h>
struct Source_1410031A0
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_1410031A0
{
    int nA; int nB; int nC; int nD;
};
struct Holder_1410031A0 { Result_1410031A0* p; };
struct Range_1410031A0
{
    Result_1410031A0* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
__forceinline void SetRange(Range_1410031A0& r, Result_1410031A0* p, int n, int s)
{
    r.pResult = p;
    r.nCount = n; r.nStart = s;
}
void* sub_0000000141006D10(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141006D10

// 0x00000001410031A0
void* sub_00000001410031A0(void* p1, Source_1410031A0* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    Result_1410031A0 tResult; _mm_storeu_ps((float*)&tResult, _mm_setzero_ps());
    Range_1410031A0 tFirst; Range_1410031A0 tSecond;
    Holder_1410031A0 tHeld = { &tResult };
    SetRange(tFirst, &tResult, pSource->nCount, 0);
    SetRange(tSecond, tHeld.p, pSource->nCount, 0);
    struct { int n; } tFlags = { nFlags };
    return sub_0000000141006D10(p1, pSource, p3, p4, &tFirst, &tSecond, tFlags.n, false, pExtra);
}
