struct Source_141087190
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141087190
{
    int nA;   // 0x00
    int nB;   // 0x04
    int nC;   // 0x08
    int nD;   // 0x0C
};
struct Range_141087190
{
    Result_141087190* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_00000001410893A0(void* p1, Source_141087190* pSource, void* p3, void* p4, Range_141087190* pFirst, Range_141087190* pSecond, int nFlags, void* pDropped, void* pExtra);   // 0x00000001410893A0

// Runs 0x1410893A0 over the source with two ranges that both start at 0 and share one zeroed 16-byte result.
// 0x0000000141087190
void* sub_0000000141087190(void* p1, Source_141087190* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    Result_141087190 tResult = {};
    Range_141087190 tFirst;
    tFirst.pResult = &tResult;
    tFirst.nCount = pSource->nCount;
    tFirst.nStart = 0;
    Range_141087190 tSecond;
    tSecond.pResult = &tResult;
    tSecond.nCount = pSource->nCount;
    tSecond.nStart = 0;
    return sub_00000001410893A0(p1, pSource, p3, p4, &tFirst, &tSecond, nFlags, 0, pExtra);
}
