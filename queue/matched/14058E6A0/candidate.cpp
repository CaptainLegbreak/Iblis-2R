#include <atomic>

// The shared pointer's control block.
struct RefCount_14058E6A0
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

struct WeakPtr_14058E6A0
{
    void* pObject;                  // 0x00
    RefCount_14058E6A0* pRep;       // 0x08
};
struct StrongPtr_14058E6A0
{
    void* pObject = nullptr;
    RefCount_14058E6A0* pRep = nullptr;

    StrongPtr_14058E6A0(const WeakPtr_14058E6A0& tWeak)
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

    ~StrongPtr_14058E6A0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_14058E6A0
{
    char aUnk00[0x40];                          // 0x00
    WeakPtr_14058E6A0 tObject;                  // 0x40

    bool IsAlive();
};

// Whether the weakly held object still exists: takes a strong reference for the check and drops it again.
// 0x000000014058E6A0
bool Owner_14058E6A0::IsAlive()
{
    return StrongPtr_14058E6A0(tObject).pObject != nullptr;
}
