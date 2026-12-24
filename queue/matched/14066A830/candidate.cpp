// True when nTarget is nStart or one of the records reachable from it through the two 16-bit child links of each
// 0xE8-byte record (depth-first, with an explicit stack of 64; overflowing it asserts).
#include "D2Assert.h"

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
extern Buffer g_0000000141D3A040;   // 0x0000000141D3A040

struct Record_000000014066A830
{
    int n00;                // 0x00
    short nChild0;          // 0x04
    short nChild1;          // 0x06
    char pad08[0xE0];
};

// 0x000000014066A830
int sub_000000014066A830(int nStart, int nTarget)
{
    if (!nStart)
        return 0;
    const Record_000000014066A830* pRecords = static_cast<const Record_000000014066A830*>(g_0000000141D3A040.pData);
    int aStack[64];
    long long nCount = 1;
    aStack[0] = nStart;
    do
    {
        int nCurrent = aStack[--nCount];
        if (nTarget == nCurrent)
            return 1;
        const Record_000000014066A830* pRecord = &pRecords[nCurrent];
        if (pRecord->nChild0)
        {
            aStack[nCount++] = pRecord->nChild0;
            if (pRecord->nChild1)
                aStack[nCount++] = pRecord->nChild1;
        }
        D2_ASSERT(nCount < 64);
    } while (nCount);
    return 0;
}
