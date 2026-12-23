struct Source_141087320
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141087320
{
    int a[2];   // 0x00
};
struct Range_141087320
{
    Result_141087320* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_000000014108A370(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x000000014108A370

// Runs 0x14108A370 over the source with two ranges that both start at 0 and share one zeroed 8-byte result.
// 0x0000000141087320
void* sub_0000000141087320(void* p1, Source_141087320* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    int nFlags = nFlags_p;
    Result_141087320 tResult = {};
    Range_141087320 tFirst = {&tResult, pSource->nCount, 0};
    Range_141087320 tSecond = {&tResult, pSource->nCount, 0};
    return sub_000000014108A370(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), nFlags, nFlags, pExtra);
}
