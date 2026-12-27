// argument 8 of sub_0000000141004AD0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Source_141002E20
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141002E20
{
    int nA[3];
};

struct Range_141002E20
{
    Result_141002E20* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
__forceinline void SetRange(Range_141002E20& r, Result_141002E20* p, int n, int s)
{
    r.pResult = p;
    r.nCount = n; r.nStart = s;
}
void* sub_0000000141004AD0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141004AD0

// 0x0000000141002E20
void* sub_0000000141002E20(void* p1, Source_141002E20* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    Result_141002E20 tResult; tResult.nA[0]=0;tResult.nA[1]=0;tResult.nA[2]=0;
    Range_141002E20 tFirst = {&tResult, pSource->nCount, 0};
    Range_141002E20 tSecond = {&tResult, pSource->nCount, 0};
    struct { int n; } tFlags = { nFlags };
    return sub_0000000141004AD0(p1, pSource, p3, p4, &tFirst, &tSecond, tFlags.n, false, pExtra);
}
