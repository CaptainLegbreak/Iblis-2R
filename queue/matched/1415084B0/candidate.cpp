#include <atomic>

struct RefCount_1415084B0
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

struct WeakPtr_1415084B0
{
    void* pObject;                  // 0x10
    RefCount_1415084B0* pRep;       // 0x18
};
struct StrongPtr_1415084B0
{
    void* pObject = nullptr;
    RefCount_1415084B0* pRep = nullptr;

    StrongPtr_1415084B0(const WeakPtr_1415084B0& tWeak)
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

    ~StrongPtr_1415084B0()
    {
        if (pRep)
            pRep->Release();
    }
    void* Get() const { return pObject; }
    bool IsNull() const { return pObject == nullptr; }
};
struct Owner_1415084B0
{
    char pad00[0x10];
    WeakPtr_1415084B0 tObject;      // 0x10
};

// Whether the weakly held object is gone: locks it (failing when no strong reference is left), checks the pointer,
// then drops the temporary strong reference.
// 0x00000001415084B0
bool sub_00000001415084B0(Owner_1415084B0* pOwner)
{
    return StrongPtr_1415084B0(pOwner->tObject).IsNull();
}
