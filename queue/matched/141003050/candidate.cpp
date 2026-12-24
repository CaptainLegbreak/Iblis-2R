struct Source_141003050
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141003050
{
    int a[2];   // 0x00
};
struct Range_141003050
{
    Result_141003050* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_00000001410060A0(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x00000001410060A0

// Runs 0x1410060A0 over the source with two ranges that both start at 0 and share one zeroed 8-byte result.
// 0x0000000141003050
void* sub_0000000141003050(void* p1, Source_141003050* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    int nFlags = nFlags_p;
    Result_141003050 tResult = {};
    Range_141003050 tFirst = {&tResult, pSource->nCount, 0};
    Range_141003050 tSecond = {&tResult, pSource->nCount, 0};
    return sub_00000001410060A0(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), nFlags, nFlags, pExtra);
}
