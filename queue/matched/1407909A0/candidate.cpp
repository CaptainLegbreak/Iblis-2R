// Clears an array of shared-object pointers: drops each element's reference (the last one destroys the object and
// frees it through the free hook or the default free), then frees the storage and resets count and capacity.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_140779710
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

__forceinline void Free_1407909A0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

__forceinline void Release_1407909A0(Shared_140779710* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        Free_1407909A0(pShared);
    }
}

__forceinline void ReleaseRange_1407909A0(Shared_140779710** pSlots, int nCount)
{
    Shared_140779710** pEnd = pSlots + (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        Release_1407909A0(pEnd[i]);
}

struct SharedArray_1407909A0
{
    Shared_140779710** pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void Clear();
};

// 0x00000001407909A0
void SharedArray_1407909A0::Clear()
{
    ReleaseRange_1407909A0(pData, nCount);
    nCount = 0;
    if (pData)
    {
        Free_1407909A0(pData);
        pData = nullptr;
    }
    nCapacity = 0;
}
