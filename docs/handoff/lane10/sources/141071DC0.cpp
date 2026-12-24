struct Range_140FEDAF0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    bool IsEmpty() const { return !pData || !nCount; }
};

struct Batch_140FEDAF0
{
    int n00;                                // 0x00
    int nItems;                             // 0x04
    char aPad08[0x68 - 8];
    Range_140FEDAF0 tPrimary;               // 0x68
    Range_140FEDAF0 tFallback;              // 0x78
};

struct Object_140FF0160;
struct Batch_140FF0160;
bool sub_0000000140FF0160(Object_140FF0160* pThis, const Batch_140FF0160* pBatch);   // 0x0000000140FF0160
bool sub_0000000140FF0240(void* pContext, Batch_140FEDAF0* pBatch, const Range_140FEDAF0* pRange);   // 0x0000000140FF0240
bool sub_0000000140FF0570(void* pContext, Batch_140FEDAF0* pBatch);   // 0x0000000140FF0570
void sub_0000000140FF7D50(void* pStats, Batch_140FEDAF0* pBatch);   // 0x0000000140FF7D50

// Runs a batch with its own range, or with the fallback one when that is valid and its own is empty.
// 0x0000000140FEDAF0
bool sub_0000000140FEDAF0(void* pContext, void* pStats, Batch_140FEDAF0* pBatch)
{
    Range_140FEDAF0 tRange = pBatch->tPrimary;
    if (!pBatch->tFallback.IsEmpty())
    {
        if (!sub_0000000140FF0160((Object_140FF0160*)pBatch, (const Batch_140FF0160*)&pBatch->tFallback))
            return false;
        if (tRange.IsEmpty())
            tRange = pBatch->tFallback;
    }
    bool bResult = true;
    if (pBatch->nItems)
    {
        if (!tRange.IsEmpty())
            bResult = sub_0000000140FF0240(pContext, pBatch, &tRange);
        else
            bResult = sub_0000000140FF0570(pContext, pBatch);
        sub_0000000140FF7D50(pStats, pBatch);
    }
    return bResult;
}
