typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_1407E9A20
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount;                // 0x08
};

struct RefArray_1407E9A20
{
    RefCounted_1407E9A20** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};

// Releases every element, then frees the storage.
// 0x00000001407E9A20
void sub_00000001407E9A20(RefArray_1407E9A20* pArray)
{
    if (pArray->pData)
    {
        RefCounted_1407E9A20** pEnd = pArray->pData + pArray->nCount;
        for (long long i = -(int)pArray->nCount; i < 0; ++i)
        {
            RefCounted_1407E9A20* pItem = pEnd[i];
            if (pItem && _InterlockedExchangeAdd(&pItem->nRefCount, -1) == 1)
                pItem->Destroy();
        }
        if (pArray->pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pArray->pData, 0);
            else
                sub_00000001407E3030(pArray->pData, 0);
            pArray->pData = nullptr;
        }
    }
}
