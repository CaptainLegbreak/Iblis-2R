#include <atomic>
// Locks the weak pointer at +0x18/+0x20 and, when the object is still alive, calls its slot 7 (+0x38) with the argument; then drops
// the temporary strong reference (destroying the object and the control block when they were the last).

struct RefCount_141307350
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
struct Target_141307350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Notify(void* pArg);                      // 0x38
};
struct Owner_141307350
{
    char aUnk00[0x18];
    Target_141307350* pTarget;                     // 0x18
    RefCount_141307350* pRep;                      // 0x20
};

// 0x0000000141307350
void sub_0000000141307350(Owner_141307350* pOwner, void* pArg)
{
    RefCount_141307350* pRep = pOwner->pRep;
    if (!pRep || !pRep->IncrefNz())
        return;
    Target_141307350* pTarget = pOwner->pTarget;
    if (pTarget)
        pTarget->Notify(pArg);
    pRep->Decref();
}
