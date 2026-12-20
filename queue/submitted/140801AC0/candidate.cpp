// Clears an array of shared-object pointers: drops each element's reference (the last one destroys the object and
// frees it through the free hook or the default free), then frees the storage and resets count and capacity.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called through the same two-argument free hook signature as g_141DE7278

struct Shared_1407EA830
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

__forceinline void Free_140801AC0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

__forceinline void Release_140801AC0(Shared_1407EA830* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_140801AC0(pShared);
    }
}

__forceinline void ReleaseRange_140801AC0(Shared_1407EA830** pSlots, int nCount)
{
    Shared_1407EA830** pEnd = pSlots + (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        Release_140801AC0(pEnd[i]);
}

struct SharedArray_140801AC0
{
    Shared_1407EA830** pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void Clear();
};

// 0x0000000140801AC0
void SharedArray_140801AC0::Clear()
{
    ReleaseRange_140801AC0(pData, nCount);
    nCount = 0;
    if (pData)
    {
        Free_140801AC0(pData);
        pData = nullptr;
    }
    nCapacity = 0;
}
