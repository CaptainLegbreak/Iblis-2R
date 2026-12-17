extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1407E8880(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct RefCounted_1407E8880
{
    virtual void Destroy(int nFlags);       // 0x00
    volatile long nRefCount;                // 0x08
};

struct RefArray_1407E8880
{
    RefCounted_1407E8880** pData;           // 0x00
    unsigned int nCount;                    // 0x08
};

inline void Release_1407E8880(RefCounted_1407E8880* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        pObject->Destroy(0);
        Free_1407E8880(pObject);
    }
}

// Releases every reference in the array, then frees its storage.
// 0x00000001407E8880
void sub_00000001407E8880(RefArray_1407E8880* pArray)
{
    if (pArray->pData)
    {
        RefCounted_1407E8880** pEnd = pArray->pData + pArray->nCount;
        for (long long i = -(int)pArray->nCount; i < 0; ++i)
            Release_1407E8880(pEnd[i]);
        if (pArray->pData)
        {
            Free_1407E8880(pArray->pData);
            pArray->pData = nullptr;
        }
    }
}
