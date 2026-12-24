// iblis: std:c++17
#include <atomic>

// The shared pointer's control block.
struct RefCount_140BF6B40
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

struct WeakPtr_140BF6B40
{
    void* pObject;                  // 0x00
    RefCount_140BF6B40* pRep;       // 0x08
};
struct StrongPtr_140BF6B40
{
    void* pObject = nullptr;
    RefCount_140BF6B40* pRep = nullptr;

    StrongPtr_140BF6B40(const WeakPtr_140BF6B40& tWeak)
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

    ~StrongPtr_140BF6B40()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_140BF6B40
{
    void* pVtbl;                            // 0x00
    WeakPtr_140BF6B40 tObject;              // 0x08
    void* pCallback;                        // 0x18
    unsigned char nFlag;                    // 0x20
};
void sub_0000000140BF65A0(void* pCallback, int nCode, unsigned char nFlag, void* pArg);   // 0x0000000140BF65A0

// When the owner is still alive, passes the code, the flag and the argument on.
// 0x0000000140BF6B40
void sub_0000000140BF6B40(Owner_140BF6B40* pThis, const int* pCode, void* pArg)
{
    int nCode = *pCode;
    if (StrongPtr_140BF6B40(pThis->tObject).pObject)
        sub_0000000140BF65A0(pThis->pCallback, nCode, pThis->nFlag, pArg);
}
