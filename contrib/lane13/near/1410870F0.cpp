#include <string.h>
struct Source_141002E20
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141002E20
{
    long long a; int b;
};
struct Range_141002E20
{
    Result_141002E20* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_0000000141004AD0(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x0000000141004AD0

// Runs 0x141004AD0 over the source with two ranges that both start at 0 and share one zeroed 12-byte result.
// 0x0000000141002E20
void* sub_0000000141002E20(void* p1, Source_141002E20* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    int nFlags = nFlags_p;
    Result_141002E20 tResult;
    memset(&tResult, 0, sizeof(tResult));
    Range_141002E20 tFirst = {&tResult, pSource->nCount, 0};
    Range_141002E20 tSecond = {&tResult, pSource->nCount, 0};
    return sub_0000000141004AD0(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), nFlags, true, pExtra);
}
