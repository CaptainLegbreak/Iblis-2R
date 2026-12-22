#include <atomic>

// The shared pointer's control block.
struct RefCount_140C77FA0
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

struct WeakPtr_140C77FA0
{
    void* pObject;                  // 0x00
    RefCount_140C77FA0* pRep;       // 0x08
};
struct StrongPtr_140C77FA0
{
    void* pObject = nullptr;
    RefCount_140C77FA0* pRep = nullptr;

    StrongPtr_140C77FA0(const WeakPtr_140C77FA0& tWeak)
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

    ~StrongPtr_140C77FA0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_140C77FA0
{
    void* pVtbl;                            // 0x00
    WeakPtr_140C77FA0 tObject;              // 0x08
    void* pContext;                         // 0x18
};
void sub_0000000140C77820(void* pContext, unsigned long long nFirst, unsigned long long nSecond, void* pArg);   // 0x0000000140C77820

// When the owner is still alive, passes the two values and the argument on.
// 0x0000000140C77FA0
void sub_0000000140C77FA0(Owner_140C77FA0* pThis, const unsigned long long* pFirst, const unsigned long long* pSecond, void* pArg)
{
    unsigned long long nSecond = *pSecond;
    unsigned long long nFirst = *pFirst;
    if (StrongPtr_140C77FA0(pThis->tObject).pObject)
        sub_0000000140C77820(pThis->pContext, nFirst, nSecond, pArg);
}
