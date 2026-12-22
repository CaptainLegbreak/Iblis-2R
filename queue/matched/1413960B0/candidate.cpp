#include <atomic>

struct RefCount_1413960B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;    // 0x08
    std::atomic<int> nWeaks;   // 0x0C
};

inline bool IncrementIfNonZero_1413960B0(RefCount_1413960B0* pRep)
{
    int nCount;
    do
    {
        nCount = pRep->nUses.load();
        if (nCount == 0)
            return false;
    } while (!pRep->nUses.compare_exchange_strong(nCount, nCount + 1));
    return true;
}

struct Target_1413960B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Notify(void* pArg);   // slot 0x48
};

struct Owner_1413960B0
{
    char pad[0x18];
    Target_1413960B0* pTarget;   // 0x18
    RefCount_1413960B0* pRep;   // 0x20
};

// Locks the weak reference to the target; while it is alive, calls the target's slot 0x48 with the argument, then releases the lock.
// 0x00000001413960B0
void sub_00000001413960B0(Owner_1413960B0* pThis, void* pArg)
{
    RefCount_1413960B0* pRep = pThis->pRep;
    if (pRep && IncrementIfNonZero_1413960B0(pRep))
    {
        Target_1413960B0* pTarget = pThis->pTarget;
        if (pTarget)
            pTarget->Notify(pArg);
        if (pRep->nUses.fetch_sub(1) == 1)
        {
            pRep->Destroy();
            int nWeaks = pRep->nWeaks.fetch_sub(1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
