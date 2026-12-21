extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// The control block of a shared reference.
struct RefCount_140D57C10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();      // 0x10
    virtual void Destroy();      // 0x18
    volatile long nUses;         // 0x08
    volatile long nWeaks;        // 0x0C
};

inline void Release_140D57C10(RefCount_140D57C10* pRef)
{
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
        {
            pRef->Dispose();
            long n = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
            if (n - 1 == 0)
                pRef->Destroy();
        }
    }
}

inline void ReleaseWeak_140D57C10(RefCount_140D57C10* pRef)
{
    if (pRef)
    {
        long n = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (n - 1 == 0)
            pRef->Destroy();
    }
}

struct Object_140D57C10
{
    char pad00[0x10];
    void* pWeak10;                          // 0x10
    RefCount_140D57C10* pWeakRef18;         // 0x18
    void* pShared20;                        // 0x20
    RefCount_140D57C10* pRef28;             // 0x28
    void* pShared30;                        // 0x30
    RefCount_140D57C10* pRef38;             // 0x38
};

// Destructor body: drops the two shared references and then the weak reference.
// 0x0000000140D57C10
void sub_0000000140D57C10(Object_140D57C10* pThis)
{
    Release_140D57C10(pThis->pRef38);
    Release_140D57C10(pThis->pRef28);
    ReleaseWeak_140D57C10(pThis->pWeakRef18);
}
