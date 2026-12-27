struct Source_141002D90
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141002D90
{
    int a[2];   // 0x00
};
struct Range_141002D90
{
    Result_141002D90* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_0000000141004520(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x0000000141004520

// Runs 0x141004520 over the source with two ranges that both start at 0 and share one zeroed 8-byte result.
// 0x0000000141002D90
void* sub_0000000141002D90(void* p1, Source_141002D90* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    struct { int n; } tFlags = { nFlags_p };
    Result_141002D90 tResult;
    tResult.a[0] = 0;
    tResult.a[1] = 0;
    Range_141002D90 tFirst = {&tResult, pSource->nCount, 0};
    Range_141002D90 tSecond = {&tResult, pSource->nCount, 0};
    return sub_0000000141004520(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), tFlags.n, false, pExtra);
}
