typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140778900
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefCount;                // 0x08
};

struct RefArray_140778900
{
    RefCounted_140778900** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};

// Releases every element, then frees the storage.
// 0x0000000140778900
void sub_0000000140778900(RefArray_140778900* pArray)
{
    if (pArray->pData)
    {
        unsigned int nCount = pArray->nCount;
        RefCounted_140778900** pEnd = pArray->pData + nCount;
        for (long long i = -(int)nCount; i < 0; ++i)
        {
            RefCounted_140778900* pItem = pEnd[i];
            if (pItem && _InterlockedExchangeAdd(&pItem->nRefCount, -1) == 1)
                pItem->Destroy();
        }
    }
    if (pArray->pData)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pArray->pData, 0);
        else
            sub_0000000140771F10(pArray->pData, 0);
        pArray->pData = nullptr;
    }
}
