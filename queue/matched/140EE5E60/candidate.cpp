extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140EE5E60(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
void sub_0000000140EE72F0(char* pThis);   // 0x0000000140EE72F0
// iblis: differs the lock wrapper, called with the object alone; its other pointer arguments are only passed through
// non-original: noalias, for what the linker saw.
__declspec(noalias) void sub_0000000140777760(void* pThis);   // 0x0000000140777760

struct Shared_140EE5E60
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct PtrArray_140EE5E60
{
    Shared_140EE5E60** pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline PtrArray_140EE5E60(PtrArray_140EE5E60&& other) 
    {
        pData = other.pData;
        other.pData = nullptr;
        nCount = other.nCount;
        other.nCount = 0;
        nCapacity = other.nCapacity;
        other.nCapacity = 0;
    }
    __forceinline ~PtrArray_140EE5E60() { sub_0000000140777760(this); }
};

struct Queue_140EE5E60
{
    char aPad00[0x38];
    PtrArray_140EE5E60 tPending;            // 0x38
    char tLock[0x28];                       // 0x48
    int nBusy;                              // 0x70
    volatile long nSignalled;               // 0x74
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140EE5E60(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Takes the pending references under the lock, clears the signal, then drops each reference outside the lock.
// 0x0000000140EE5E60
void sub_0000000140EE5E60(Queue_140EE5E60* pThis)
{
    DroppedBuffer_140EE5E60(3);
    sub_0000000140EE72F0(reinterpret_cast<char*>(pThis));
    PtrArray_140EE5E60 tTaken(static_cast<PtrArray_140EE5E60&&>(pThis->tPending));
    _InterlockedExchange(&pThis->nSignalled, 0);
    LeaveCriticalSection(pThis->tLock);
    pThis->nBusy = 0;
    for (Shared_140EE5E60** pp = tTaken.pData, **ppEnd = tTaken.pData + tTaken.nCount; pp != ppEnd; ++pp)
    {
        Shared_140EE5E60* pShared = *pp;
        if (pShared)
        {
            *pp = nullptr;
            if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            {
                pShared->Destroy(0);
                Free_140EE5E60(pShared);
            }
        }
    }
}
