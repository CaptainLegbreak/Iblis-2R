#include <string.h>
struct Source_1410870F0
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_1410870F0
{
    long long a; int b;
};
struct Range_1410870F0
{
    Result_1410870F0* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_0000000141088DA0(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x0000000141088DA0

// Runs 0x141088DA0 over the source with two ranges that both start at 0 and share one zeroed 12-byte result.
// 0x00000001410870F0
void* sub_00000001410870F0(void* p1, Source_1410870F0* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    int nFlags = nFlags_p;
    Result_1410870F0 tResult;
    memset(&tResult, 0, sizeof(tResult));
    Range_1410870F0 tFirst = {&tResult, pSource->nCount, 0};
    Range_1410870F0 tSecond = {&tResult, pSource->nCount, 0};
    return sub_0000000141088DA0(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), nFlags, true, pExtra);
}
