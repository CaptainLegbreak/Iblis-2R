struct Range_141071DC0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    bool IsEmpty() const { return !pData || !nCount; }
};

struct Batch_141071DC0
{
    int n00;                                // 0x00
    int nItems;                             // 0x04
    char aPad08[0x68 - 8];
    Range_141071DC0 tPrimary;               // 0x68
    Range_141071DC0 tFallback;              // 0x78
};

struct Object_141074430;
struct Batch_141074430;
bool sub_0000000141074430(Object_141074430* pThis, const Batch_141074430* pBatch);   // 0x0000000141074430
bool sub_0000000141074510(void* pContext, Batch_141071DC0* pBatch, const Range_141071DC0* pRange);   // 0x0000000141074510
bool sub_0000000141074840(void* pContext, Batch_141071DC0* pBatch);   // 0x0000000141074840
void sub_000000014107C020(void* pStats, Batch_141071DC0* pBatch);   // 0x000000014107C020

// Runs a batch with its own range, or with the fallback one when that is valid and its own is empty.
// 0x0000000141071DC0
bool sub_0000000141071DC0(void* pContext, void* pStats, Batch_141071DC0* pBatch)
{
    Range_141071DC0 tRange = pBatch->tPrimary;
    if (!pBatch->tFallback.IsEmpty())
    {
        if (!sub_0000000141074430((Object_141074430*)pBatch, (const Batch_141074430*)&pBatch->tFallback))
            return false;
        if (tRange.IsEmpty())
            tRange = pBatch->tFallback;
    }
    bool bResult = true;
    if (pBatch->nItems)
    {
        if (!tRange.IsEmpty())
            bResult = sub_0000000141074510(pContext, pBatch, &tRange);
        else
            bResult = sub_0000000141074840(pContext, pBatch);
        sub_000000014107C020(pStats, pBatch);
    }
    return bResult;
}
