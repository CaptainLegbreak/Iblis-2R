extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Target_140D5F910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Notify(bool bFlag);
};

struct Object_140D5F910
{
    char unk0x00[0x10];
    Target_140D5F910* pTarget;                  // 0x10
    void* pOwner;                               // 0x18
    RefCount_0000000140847080* pRefCount;       // 0x20
};

inline bool TryLock_140D5F910(RefCount_0000000140847080* pCount)
{
    for (;;)
    {
        long nUses = pCount->nUses;
        if (!nUses)
            return false;
        if (_InterlockedCompareExchange(&pCount->nUses, nUses + 1, nUses) == nUses)
            return true;
    }
}

inline void Release_140D5F910(RefCount_0000000140847080* pCount)
{
    if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pCount->DeleteThis();
    }
}

struct SharedPtr_140D5F910
{
    void* pObject;
    RefCount_0000000140847080* pRefCount;

    SharedPtr_140D5F910(void* pWeakObject, RefCount_0000000140847080* pWeakCount)
    {
        pObject = nullptr;
        pRefCount = nullptr;
        if (pWeakCount && TryLock_140D5F910(pWeakCount))
        {
            pObject = pWeakObject;
            pRefCount = pWeakCount;
        }
    }
    ~SharedPtr_140D5F910()
    {
        if (pRefCount)
            Release_140D5F910(pRefCount);
    }
};

// Locks the weak reference to the owner; while it is alive and a target is set, notifies the target with true.
// 0x0000000140D5F910
void sub_0000000140D5F910(Object_140D5F910* pThis)
{
    Target_140D5F910* pTarget = pThis->pTarget;
    SharedPtr_140D5F910 tOwner(pThis->pOwner, pThis->pRefCount);
    if (tOwner.pObject && pTarget)
        pTarget->Notify(true);
}
