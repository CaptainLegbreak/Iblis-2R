#include <atomic>

struct Owner_140CDB6B0;

// The shared pointer's control block.
struct RefCount_140CDB6B0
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

struct WeakPtr_140CDB6B0
{
    Owner_140CDB6B0* pObject;                  // 0x00
    RefCount_140CDB6B0* pRep;       // 0x08
};
struct StrongPtr_140CDB6B0
{
    Owner_140CDB6B0* pObject = nullptr;
    RefCount_140CDB6B0* pRep = nullptr;

    StrongPtr_140CDB6B0(const WeakPtr_140CDB6B0& tWeak)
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

    ~StrongPtr_140CDB6B0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Target_140CDB6B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Notify(bool bFlag);        // 0x28
};
struct Object_140CDB6B0
{
    char _unk0x00[0x10];
    Target_140CDB6B0* pTarget;              // 0x10
    WeakPtr_140CDB6B0 tOwner;               // 0x18
};

// While the owner is alive and a target is set, notifies the target with true.
// 0x0000000140CDB6B0
void sub_0000000140CDB6B0(Object_140CDB6B0* pThis)
{
    Target_140CDB6B0* pTarget = pThis->pTarget;
    StrongPtr_140CDB6B0 tOwner(pThis->tOwner);
    if (tOwner.pObject && pTarget)
        pTarget->Notify(true);
}
