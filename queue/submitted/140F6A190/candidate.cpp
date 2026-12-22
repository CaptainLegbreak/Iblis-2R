extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F6A190(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
void sub_0000000140F6B620(char* pThis);   // 0x0000000140F6B620
// iblis: differs the lock wrapper, called with the object alone; its other pointer arguments are only passed through
// non-original: noalias, for what the linker saw.
__declspec(noalias) void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880

struct Shared_140F6A190
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct PtrArray_140F6A190
{
    Shared_140F6A190** pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline PtrArray_140F6A190(PtrArray_140F6A190&& other) 
    {
        pData = other.pData;
        other.pData = nullptr;
        nCount = other.nCount;
        other.nCount = 0;
        nCapacity = other.nCapacity;
        other.nCapacity = 0;
    }
    __forceinline ~PtrArray_140F6A190() { sub_00000001407E8880(this); }
};

struct Queue_140F6A190
{
    char aPad00[0x38];
    PtrArray_140F6A190 tPending;            // 0x38
    char tLock[0x28];                       // 0x48
    int nBusy;                              // 0x70
    volatile long nSignalled;               // 0x74
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140F6A190(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Takes the pending references under the lock, clears the signal, then drops each reference outside the lock.
// 0x0000000140F6A190
void sub_0000000140F6A190(Queue_140F6A190* pThis)
{
    DroppedBuffer_140F6A190(3);
    sub_0000000140F6B620(reinterpret_cast<char*>(pThis));
    PtrArray_140F6A190 tTaken(static_cast<PtrArray_140F6A190&&>(pThis->tPending));
    _InterlockedExchange(&pThis->nSignalled, 0);
    LeaveCriticalSection(pThis->tLock);
    pThis->nBusy = 0;
    for (Shared_140F6A190** pp = tTaken.pData, **ppEnd = tTaken.pData + tTaken.nCount; pp != ppEnd; ++pp)
    {
        Shared_140F6A190* pShared = *pp;
        if (pShared)
        {
            *pp = nullptr;
            if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            {
                pShared->Destroy(0);
                Free_140F6A190(pShared);
            }
        }
    }
}
