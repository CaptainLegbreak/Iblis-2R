struct Allocator_1409AC7C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Batch_1409AC7C0
{
    char pad00[0x8];
    void* pData;                            // 0x08
    char pad10[0x18];
    Allocator_1409AC7C0* pAllocator;        // 0x28
};

struct Context_1409AC7C0
{
    char pad00[0xC0];
    Allocator_1409AC7C0* pAllocator;        // 0xC0
};

struct Items_1409AC7C0
{
    void* pTarget;                          // 0x00
    unsigned long long* pIds;               // 0x08
    unsigned int nCount;                    // 0x10
};

int sub_00000001409AC8D0(Context_1409AC7C0* pContext, unsigned long long* pKeys, unsigned int nCount, Batch_1409AC7C0** ppBatch);   // 0x00000001409AC8D0
int sub_00000001409BA3C0(Context_1409AC7C0* pContext, void* pTarget, Batch_1409AC7C0* pBatch, Items_1409AC7C0* pItems);   // 0x00000001409BA3C0

// Builds one batch for the items; when that cannot be done in one go, splits the items in two halves and recurses,
// failing with E_FAIL if either half fails. Frees a batch that was built but not used.
// 0x00000001409AC7C0
int sub_00000001409AC7C0(Context_1409AC7C0* pContext, void* pTarget, unsigned long long* pIds, unsigned long long* pKeys, unsigned int nCount)
{
    if (!nCount)
        return 0;
    Batch_1409AC7C0* pBatch = nullptr;
    int hr = sub_00000001409AC8D0(pContext, pKeys, nCount, &pBatch);
    if (hr >= 0)
    {
        if (!pBatch)
        {
            unsigned int nHalf = nCount >> 1;
            hr = sub_00000001409AC7C0(pContext, pTarget, pIds, pKeys, nHalf);
            int hrSecond = sub_00000001409AC7C0(pContext, pTarget, pIds + nHalf, pKeys + nHalf, nCount - nHalf);
            if (hr || hrSecond)
                hr = 0x80004005;
        }
        else
        {
            Items_1409AC7C0 tItems = { pTarget, pIds, nCount };
            hr = sub_00000001409BA3C0(pContext, pTarget, pBatch, &tItems);
            return hr;
        }
    }
    Batch_1409AC7C0* pOld = pBatch;
    Allocator_1409AC7C0* pAllocator = pContext->pAllocator;
    if (pOld)
    {
        pOld->pAllocator->Free(pOld->pData);
        pAllocator->Free(pOld);
    }
    return hr;
}
