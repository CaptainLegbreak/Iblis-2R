#include <intrin.h>
#include <new>

class RefCount_14131A250
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Object_14131A250;

// A shared reference that takes a count only while the object is still alive, and drops it at the end.
struct Handle_14131A250
{
    Object_14131A250* p;
    RefCount_14131A250* pRefCount;

    Handle_14131A250(Object_14131A250* pIn, RefCount_14131A250* pCountIn) : p(pIn), pRefCount(pCountIn)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            p = nullptr;
    }
    ~Handle_14131A250()
    {
        RefCount_14131A250* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct WeakRef_14131A250
{
    Object_14131A250* p;
    RefCount_14131A250* pRefCount;
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F7030[];   // 0x00000001417F7030

struct Callable_14131A250
{
    void** pVtbl;
    Object_14131A250* pObject;          // 0x08
    RefCount_14131A250* pRefCount;      // 0x10
};

// Builds the callable from a weak reference: locks it, copies the locked reference in, then drops the lock.
// 0x000000014131A250
Callable_14131A250* sub_000000014131A250(Callable_14131A250* pWhere, const WeakRef_14131A250* pSource)
{
    Handle_14131A250 tLocked(pSource->p, pSource->pRefCount);
    pWhere->pVtbl = g_0000000141717548;
    Handle_14131A250* pHeld = new (&pWhere->pObject) Handle_14131A250(tLocked.p, tLocked.pRefCount);
    (void)pHeld;
    pWhere->pVtbl = g_00000001417F7030;
    return pWhere;
}
