extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedDecrement)

// The shared control block of a weak reference (use count at 0x08, weak count at 0x0C).
struct RefCount_141396330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;        // 0x08
    volatile long nWeaks;       // 0x0C
};

struct Target_141396330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int Check();
};

bool sub_0000000141394E50(void* pOwner);   // 0x0000000141394E50

struct Watcher_141396330
{
    void* pVtbl;                    // 0x00
    void* pOwner;                   // 0x08
    char _unk0x10[8];
    Target_141396330* pTarget;      // 0x18
    RefCount_141396330* pRef;       // 0x20
};

// Takes a use reference unless the object is already gone.
inline bool IncrefNz_141396330(RefCount_141396330* pRef)
{
    long nUses;
    do
    {
        nUses = pRef->nUses;
        if (nUses == 0)
            return false;
    } while (_InterlockedCompareExchange(&pRef->nUses, nUses + 1, nUses) != nUses);
    return true;
}

inline void Decref_141396330(RefCount_141396330* pRef)
{
    if (_InterlockedDecrement(&pRef->nUses) == 0)
    {
        pRef->Destroy();
        if (_InterlockedDecrement(&pRef->nWeaks) == 0)
            pRef->DeleteThis();
    }
}

// Returns nonzero when the watched object is gone, its check says so, or the owner rejects it.
// 0x0000000141396330
int sub_0000000141396330(Watcher_141396330* pWatcher)
{
    int nResult = 1;
    RefCount_141396330* pRef = pWatcher->pRef;
    if (pRef && IncrefNz_141396330(pRef))
    {
        Target_141396330* pTarget = pWatcher->pTarget;
        if (pTarget)
            nResult = pTarget->Check();
        Decref_141396330(pRef);
        if (!nResult && !sub_0000000141394E50(pWatcher->pOwner))
            nResult = 1;
    }
    return nResult;
}
