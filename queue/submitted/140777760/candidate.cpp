extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140777760(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct RefCounted_140777760
{
    virtual void Destroy(int nFlags);       // 0x00
    volatile long nRefCount;                // 0x08
};

struct RefArray_140777760
{
    RefCounted_140777760** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};

inline void Release_140777760(RefCounted_140777760* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        Free_140777760(pObject);
    }
}

// Releases every reference in the array, then frees its storage.
// 0x0000000140777760
void sub_0000000140777760(RefArray_140777760* pArray)
{
    if (pArray->pData)
    {
        unsigned int nCount = pArray->nCount;
        RefCounted_140777760** pEnd = pArray->pData + nCount;
        for (long long i = -(int)nCount; i < 0; ++i)
            Release_140777760(pEnd[i]);
    }
    if (pArray->pData)
    {
        Free_140777760(pArray->pData);
        pArray->pData = nullptr;
    }
}
