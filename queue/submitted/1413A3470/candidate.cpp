#include <atomic>
// Locks the weak pointer at +0x8/+0x10 and, when the object is still alive, calls its slot 1 (+0x8); then drops
// the temporary strong reference (destroying the object and the control block when they were the last).

struct RefCount_1413A3470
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
struct Target_1413A3470
{
    virtual void Slot0();
    virtual void Notify();                      // 0x8
};
struct Owner_1413A3470
{
    char aUnk00[0x8];
    Target_1413A3470* pTarget;                     // 0x08
    RefCount_1413A3470* pRep;                      // 0x10
};

// 0x00000001413A3470
void sub_00000001413A3470(Owner_1413A3470* pOwner)
{
    RefCount_1413A3470* pRep = pOwner->pRep;
    if (!pRep || !pRep->IncrefNz())
        return;
    Target_1413A3470* pTarget = pOwner->pTarget;
    if (pTarget)
        pTarget->Notify();
    pRep->Decref();
}
