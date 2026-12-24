#include <atomic>
// Locks the weak pointer at +0x18/+0x20 and, when the object is still alive, calls its slot 8 (+0x40) with the argument; then drops
// the temporary strong reference (destroying the object and the control block when they were the last).

struct RefCount_1413072D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                     // 0x10
    virtual void DeleteThis();                  // 0x18
    std::atomic<int> nUses;                        // 0x08
    std::atomic<int> nWeaks;                       // 0x0C

    bool IncrefNz()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Decwref()
    {
        int nWeaksLeft = nWeaks.fetch_sub(1);
        if (nWeaksLeft - 1 == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};
struct Target_1413072D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Notify(void* pArg);                      // 0x40
};
struct Owner_1413072D0
{
    char aUnk00[0x18];
    Target_1413072D0* pTarget;                     // 0x18
    RefCount_1413072D0* pRep;                      // 0x20
};

// 0x00000001413072D0
void sub_00000001413072D0(Owner_1413072D0* pOwner, void* pArg)
{
    RefCount_1413072D0* pRep = pOwner->pRep;
    if (!pRep || !pRep->IncrefNz())
        return;
    Target_1413072D0* pTarget = pOwner->pTarget;
    if (pTarget)
        pTarget->Notify(pArg);
    pRep->Decref();
}
