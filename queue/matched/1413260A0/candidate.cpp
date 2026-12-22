#include <atomic>
#include <intrin.h>

// The game's shared_ptr control block.
struct RefCount_1413260A0
{
    virtual ~RefCount_1413260A0();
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

struct WeakPtr_1413260A0
{
    void* pObject;                          // 0x00
    RefCount_1413260A0* pCount;             // 0x08
};
struct SharedPtr_1413260A0
{
    void* pObject;                          // 0x00
    RefCount_1413260A0* pCount;             // 0x08

    __forceinline SharedPtr_1413260A0(void* pTheObject, RefCount_1413260A0* pTheCount) : pObject(pTheObject), pCount(pTheCount)
    {
        if (pCount && !pCount->AddRefLock())
            pObject = nullptr;
    }
    __forceinline ~SharedPtr_1413260A0()
    {
        if (pCount)
            pCount->Release();
    }
};
void sub_000000014131CDE0(void* pObject, void* p2, void* p3, SharedPtr_1413260A0* pShared);   // 0x000000014131CDE0

struct Functor_1413260A0
{
    void* unk0x00;                          // 0x00
    void* pObject;                          // 0x08

    void Call(void** pp2, void** pp3, WeakPtr_1413260A0&& p);
};

// Calls the bound function with the two arguments and the shared pointer it takes over.
// 0x00000001413260A0
void Functor_1413260A0::Call(void** pp2, void** pp3, WeakPtr_1413260A0&& p)
{
    void* pTaken = p.pObject;
    RefCount_1413260A0* pCount = p.pCount;
    p.pObject = nullptr;
    p.pCount = nullptr;
    void* p3 = *pp3;
    void* p2 = *pp2;
    void* pTarget = pObject;
    WeakPtr_1413260A0 tShared = { pTaken, pCount };
    if (pCount && !pCount->AddRefLock())
        tShared.pObject = nullptr;
    sub_000000014131CDE0(pTarget, p2, p3, (SharedPtr_1413260A0*)&tShared);
    if (pCount)
        pCount->Release();
}
