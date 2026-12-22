struct Source_1410872A0
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Range_1410872A0
{
    float* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_0000000141089EE0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, bool bH, void* pI);   // 0x0000000141089EE0
// Hands the search a float result to fill and two ranges over the source's elements that share it.
// 0x00000001410872A0
void* sub_00000001410872A0(void* p1, Source_1410872A0* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    float fResult = 0.0f;
    Range_1410872A0 tFirst = { &fResult, pSource->nCount, 0 };
    Range_1410872A0 tSecond = { &fResult, pSource->nCount, 0 };
    return sub_0000000141089EE0(p1, pSource, p3, p4, &tFirst, &tSecond, nFlags, false, pExtra);
}
