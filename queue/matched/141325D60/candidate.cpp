#include <atomic>
#include <intrin.h>

// The game's shared_ptr control block.
struct RefCount_141325D60
{
    virtual ~RefCount_141325D60();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline int GetUses() const { return nUses.load(std::memory_order_seq_cst); }
    __forceinline bool AddRefLock()
    {
        _ReadWriteBarrier();
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        return false;
    }
    __forceinline void ReleaseWeak()
    {
        if (nWeaks.fetch_sub(1) - 1 == 0)
            Delete();
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct WeakPtr_141325D60
{
    void* pObject;                          // 0x00
    RefCount_141325D60* pCount;             // 0x08
};
struct SharedPtr_141325D60
{
    void* pObject;                          // 0x00
    RefCount_141325D60* pCount;             // 0x08

    __forceinline SharedPtr_141325D60(void* pTheObject, RefCount_141325D60* pTheCount) : pObject(pTheObject), pCount(pTheCount)
    {
        if (pCount && !pCount->AddRefLock())
            pObject = nullptr;
    }
    __forceinline ~SharedPtr_141325D60()
    {
        if (pCount)
            pCount->Release();
    }
};
void sub_000000014131E350(void* pObject, void* p2, void* p3, SharedPtr_141325D60* pShared);   // 0x000000014131E350

struct Functor_141325D60
{
    void* unk0x00;                          // 0x00
    void* pObject;                          // 0x08

    void Call(void** pp2, void** pp3, WeakPtr_141325D60&& p);
};

// Calls the bound function with the two arguments and the shared pointer it takes over.
// 0x0000000141325D60
void Functor_141325D60::Call(void** pp2, void** pp3, WeakPtr_141325D60&& p)
{
    void* pTaken = p.pObject;
    RefCount_141325D60* pCount = p.pCount;
    p.pObject = nullptr;
    p.pCount = nullptr;
    void* p3 = *pp3;
    void* p2 = *pp2;
    void* pTarget = pObject;
    WeakPtr_141325D60 tShared = { pTaken, pCount };
    if (pCount && !pCount->AddRefLock())
        tShared.pObject = nullptr;
    sub_000000014131E350(pTarget, p2, p3, (SharedPtr_141325D60*)&tShared);
    if (pCount)
        pCount->Release();
}
