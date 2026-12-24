#include <atomic>

// The shared control block of a weak reference (use count at 0x08, weak count at 0x0C).
struct RefCount_1413074D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;        // 0x08
    std::atomic<int> nWeaks;       // 0x0C
};

struct Target_1413074D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int Check();
};

bool sub_0000000141305FF0(void* pOwner);   // 0x0000000141305FF0

struct Watcher_1413074D0
{
    void* pVtbl;                    // 0x00
    void* pOwner;                   // 0x08
    char _unk0x10[8];
    Target_1413074D0* pTarget;      // 0x18
    RefCount_1413074D0* pRef;       // 0x20
};

// Takes a use reference unless the object is already gone.
inline bool IncrefNz_1413074D0(RefCount_1413074D0* pRef)
{
    int nUses;
    do
    {
        nUses = pRef->nUses.load();
        if (nUses == 0)
            return false;
    } while (!pRef->nUses.compare_exchange_strong(nUses, nUses + 1));
    return true;
}

inline void Decref_1413074D0(RefCount_1413074D0* pRef)
{
    if ((pRef->nUses.fetch_sub(1) - 1) == 0)
    {
        pRef->Destroy();
        if ((pRef->nWeaks.fetch_sub(1) - 1) == 0)
            pRef->DeleteThis();
    }
}

// Returns nonzero when the watched object is gone, its check says so, or the owner rejects it.
// 0x00000001413074D0
int sub_00000001413074D0(Watcher_1413074D0* pWatcher)
{
    int nResult = 1;
    RefCount_1413074D0* pRef = pWatcher->pRef;
    if (pRef && IncrefNz_1413074D0(pRef))
    {
        Target_1413074D0* pTarget = pWatcher->pTarget;
        if (pTarget)
            nResult = pTarget->Check();
        Decref_1413074D0(pRef);
        if (!nResult && !sub_0000000141305FF0(pWatcher->pOwner))
            nResult = 1;
    }
    return nResult;
}
