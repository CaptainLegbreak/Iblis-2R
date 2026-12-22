#include <atomic>

struct Owner_140D5F910;

// The shared pointer's control block.
struct RefCount_140D5F910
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

struct WeakPtr_140D5F910
{
    Owner_140D5F910* pObject;                  // 0x00
    RefCount_140D5F910* pRep;       // 0x08
};
struct StrongPtr_140D5F910
{
    Owner_140D5F910* pObject = nullptr;
    RefCount_140D5F910* pRep = nullptr;

    StrongPtr_140D5F910(const WeakPtr_140D5F910& tWeak)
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

    ~StrongPtr_140D5F910()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Target_140D5F910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Notify(bool bFlag);        // 0x28
};
struct Object_140D5F910
{
    char _unk0x00[0x10];
    Target_140D5F910* pTarget;              // 0x10
    WeakPtr_140D5F910 tOwner;               // 0x18
};

// While the owner is alive and a target is set, notifies the target with true.
// 0x0000000140D5F910
void sub_0000000140D5F910(Object_140D5F910* pThis)
{
    Target_140D5F910* pTarget = pThis->pTarget;
    StrongPtr_140D5F910 tOwner(pThis->tOwner);
    if (tOwner.pObject && pTarget)
        pTarget->Notify(true);
}
