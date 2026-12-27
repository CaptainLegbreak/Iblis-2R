// argument 8 of sub_0000000141006720 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct Source_1410030F0
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_1410030F0
{
    float nA; float nB; float nC;
};
struct Holder_1410030F0 { Result_1410030F0* p; };
struct Range_1410030F0
{
    Result_1410030F0* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
__forceinline void SetRange(Range_1410030F0& r, Result_1410030F0* p, int n, int s)
{
    r.pResult = p;
    r.nCount = n; r.nStart = s;
}
void* sub_0000000141006720(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141006720

// 0x00000001410030F0
void* sub_00000001410030F0(void* p1, Source_1410030F0* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    Result_1410030F0 tResult; tResult.nA=0;tResult.nB=0;tResult.nC=0;
    Range_1410030F0 tFirst; Range_1410030F0 tSecond;
    Holder_1410030F0 tHeld = { &tResult };
    SetRange(tFirst, &tResult, pSource->nCount, 0);
    SetRange(tSecond, tHeld.p, pSource->nCount, 0);
    struct { int n; } tFlags = { nFlags };
    return sub_0000000141006720(p1, pSource, p3, p4, &tFirst, &tSecond, tFlags.n, false, pExtra);
}
