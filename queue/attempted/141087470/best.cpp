#include <string.h>
#include <intrin.h>
struct Source_141087470
{
    void* pData;   // 0x00
    int nCount;   // 0x08
};
struct Result_141087470
{
    int nA;   // 0x00
    int nB;   // 0x04
    int nC;   // 0x08
    int nD;   // 0x0C
};
struct Range_141087470
{
    Result_141087470* pResult;   // 0x00
    int nCount;   // 0x08
    int nStart;   // 0x0C
};
void* sub_000000014108AFE0(void* p1, Source_141087470* pSource, void* p3, void* p4, Range_141087470* pFirst, Range_141087470* pSecond, int nFlags, bool bDropped, void* pExtra);   // 0x000000014108AFE0

// Runs 0x14108AFE0 over the source with two ranges that both start at 0 and share one zeroed 16-byte result.
// 0x0000000141087470
void* sub_0000000141087470(void* p1, Source_141087470* pSource, void* p3, void* p4, int nFlags, void* pExtra)
{
    Result_141087470 tResult;
    Range_141087470 tFirst;
    Range_141087470 tSecond;
    tFirst.pResult = &tResult;
    struct
    {
        Result_141087470* p;
    } tHeld;
    tHeld.p = &tResult;
    tFirst.nCount = pSource->nCount;
    tSecond.nCount = pSource->nCount;
    memset(&tResult, 0, sizeof(tResult));
    struct
    {
        int n;
    } tFlags;
    tFlags.n = nFlags;
    tFirst.nStart = 0;
    tSecond.pResult = tHeld.p;
    tSecond.nStart = 0;
    return sub_000000014108AFE0(p1, pSource, p3, p4, &tFirst, &tSecond, tFlags.n, true, pExtra);
}
