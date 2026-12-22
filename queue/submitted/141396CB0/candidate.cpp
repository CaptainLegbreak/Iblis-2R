#include <atomic>

struct Target_141396CB0;

// The shared pointer's control block.
struct RefCount_141396CB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;     // 0x08
    std::atomic<int> nWeaks;    // 0x0C

    bool Lock()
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
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct WeakPtr_141396CB0
{
    Target_141396CB0* pObject;                  // 0x00
    RefCount_141396CB0* pRep;       // 0x08
};
struct StrongPtr_141396CB0
{
    Target_141396CB0* pObject = nullptr;
    RefCount_141396CB0* pRep = nullptr;

    StrongPtr_141396CB0(const WeakPtr_141396CB0& tWeak)
    {
        pRep = tWeak.pRep;
        if (pRep)
        {
            if (pRep->Lock())
                pObject = tWeak.pObject;
            else
                pRep = nullptr;
        }
    }

    ~StrongPtr_141396CB0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Target_141396CB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual bool Query();                   // 0x58
};
struct Owner_141396CB0
{
    char _unk0x00[0x18];
    WeakPtr_141396CB0 tTarget;              // 0x18

    bool Query() const
    {
        StrongPtr_141396CB0 tStrong(tTarget);
        if (tStrong.pObject)
            return tStrong.pObject->Query();
        return false;
    }
};
struct Holder_141396CB0
{
    char _unk0x00[8];
    Owner_141396CB0* pOwner;                // 0x08

    bool QueryTarget();
};

// Asks the owner's target (slot 11) while it is still alive; false when it is gone.
// 0x0000000141396CB0
bool Holder_141396CB0::QueryTarget()
{
    return pOwner->Query();
}
