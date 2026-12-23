#include <string.h>
struct Source_1410873C0
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_1410873C0
{
    float x; float y; float z;
};
struct Range_1410873C0
{
    Result_1410873C0* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_000000014108A9F0(void* p1, void* pSource, void* p3, void* p4, void* pFirst, void* pSecond, int nFlags, bool nDropped, void* pExtra);   // 0x000000014108A9F0

// Runs 0x14108A9F0 over the source with two ranges that both start at 0 and share one zeroed 12-byte result.
// 0x00000001410873C0
void* sub_00000001410873C0(void* p1, Source_1410873C0* pSource, void* p3, void* p4, int nFlags_p, void* pExtra)
{
    int nFlags = nFlags_p;
    Result_1410873C0 tResult;
    memset(&tResult, 0, sizeof(tResult));
    Range_1410873C0 tFirst = {&tResult, pSource->nCount, 0};
    Range_1410873C0 tSecond = {&tResult, pSource->nCount, 0};
    return sub_000000014108A9F0(p1, reinterpret_cast<void*>(pSource), p3, p4, reinterpret_cast<void*>(&tFirst), reinterpret_cast<void*>(&tSecond), nFlags, true, pExtra);
}
