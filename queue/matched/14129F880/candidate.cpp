#include <atomic>
#include <intrin.h>

// The game's shared_ptr control block.
struct RefCount_14129F880
{
    virtual ~RefCount_14129F880();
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

struct WeakPtr_14129F880
{
    void* pObject;                          // 0x00
    RefCount_14129F880* pCount;             // 0x08
};
struct SharedPtr_14129F880
{
    void* pObject;                          // 0x00
    RefCount_14129F880* pCount;             // 0x08

    __forceinline SharedPtr_14129F880(void* pTheObject, RefCount_14129F880* pTheCount) : pObject(pTheObject), pCount(pTheCount)
    {
        if (pCount && !pCount->AddRefLock())
            pObject = nullptr;
    }
    __forceinline ~SharedPtr_14129F880()
    {
        if (pCount)
            pCount->Release();
    }
};
void sub_00000001412977F0(void* pObject, void* p2, void* p3, SharedPtr_14129F880* pShared);   // 0x00000001412977F0

struct Functor_14129F880
{
    void* unk0x00;                          // 0x00
    void* pObject;                          // 0x08

    void Call(void** pp2, void** pp3, WeakPtr_14129F880&& p);
};

// Calls the bound function with the two arguments and the shared pointer it takes over.
// 0x000000014129F880
void Functor_14129F880::Call(void** pp2, void** pp3, WeakPtr_14129F880&& p)
{
    void* pTaken = p.pObject;
    RefCount_14129F880* pCount = p.pCount;
    p.pObject = nullptr;
    p.pCount = nullptr;
    void* p3 = *pp3;
    void* p2 = *pp2;
    void* pTarget = pObject;
    WeakPtr_14129F880 tShared = { pTaken, pCount };
    if (pCount && !pCount->AddRefLock())
        tShared.pObject = nullptr;
    sub_00000001412977F0(pTarget, p2, p3, (SharedPtr_14129F880*)&tShared);
    if (pCount)
        pCount->Release();
}
