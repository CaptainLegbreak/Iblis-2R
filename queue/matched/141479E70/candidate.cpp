#include <atomic>

struct RefCount_141479E70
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

struct WeakPtr_141479E70
{
    void* pObject;                  // 0x10
    RefCount_141479E70* pRep;       // 0x18
};
struct StrongPtr_141479E70
{
    void* pObject = nullptr;
    RefCount_141479E70* pRep = nullptr;

    StrongPtr_141479E70(const WeakPtr_141479E70& tWeak)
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

    ~StrongPtr_141479E70()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
    bool IsNull() const { return pObject == nullptr; }
};
struct Owner_141479E70
{
    char pad00[0x10];
    WeakPtr_141479E70 tObject;      // 0x10
};

// Whether the weakly held object is gone: locks it (failing when no strong reference is left), checks the pointer,
// then drops the temporary strong reference.
// 0x0000000141479E70
bool sub_0000000141479E70(Owner_141479E70* pOwner)
{
    return StrongPtr_141479E70(pOwner->tObject).IsNull();
}
