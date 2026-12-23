// iblis: std:c++17
#include <atomic>
#include "D2R/Allocator.h"

// Makes an object on the game's heap; null when there is no memory.
template<class T, class... A> inline T* NewObject(const A&... tArguments)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(T), 0x10);
    if (!pMemory)
        return nullptr;
    return new (pMemory) T(tArguments...);
}

// The shared pointer's control block.
struct RefCount
{
    virtual ~RefCount() {}                  // 0x00000001400784A0
    virtual int Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses{ 1 };           // 0x08
    std::atomic<long> nWeaks{ 1 };          // 0x0C

    bool AddUseIfAlive()
    {
        long nCount = nUses.load();
        while (nCount != 0)
        {
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        }
        return false;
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
template<class T> struct SharedPtr
{
    T* pObject = nullptr;                   // 0x00
    RefCount* pRep = nullptr;               // 0x08

    SharedPtr() {}
    SharedPtr(T* p, RefCount* pCount) : pObject(p), pRep(pCount) {}
    SharedPtr(const SharedPtr& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep && !pRep->AddUseIfAlive())
            pObject = nullptr;
    }
    ~SharedPtr()
    {
        if (pRep)
            pRep->Release();
    }
    SharedPtr(SharedPtr&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    SharedPtr& operator=(SharedPtr&& tOther)
    {
        T* const p = tOther.pObject;
        RefCount* const pCount = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        T* const* const ppObject = &p;      // the store and the next load go through references, which keeps their order
        pObject = *ppObject;
        RefCount* const& pHeld = pRep;
        RefCount* const pOld = pHeld;
        pRep = pCount;
        if (pOld)
            pOld->Release();
        return *this;
    }
    SharedPtr& operator=(const SharedPtr& tOther)
    {
        return *this = SharedPtr(tOther);
    }
    void Set(T* p, RefCount* pCount)
    {
        pObject = p;
        RefCount* const pOld = pRep;
        pRep = pCount;
        if (pOld)
            pOld->Release();
    }
};

// What a sound manager entry keeps: six empty words.
struct Inner
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    void* p28 = nullptr;                    // 0x28
};
struct InnerCount : RefCount
{
    Inner* pInner;                          // 0x10

    explicit InnerCount(Inner* p) : pInner(p) {}
    int Slot1() override;                   // 0x0000000140087430
    void Destroy() override;                // 0x0000000140D5FA10
    void DeleteThis() override;             // 0x0000000140087400
};
struct Outer
{
    SharedPtr<Inner> tInner;                // 0x00
};
struct OuterCount : RefCount
{
    // The object's memory; Destroy ends it, not the block's own destructor.
    union Storage
    {
        Outer tOuter;

        Storage() : tOuter() {}
        ~Storage() {}
    } tStorage;                             // 0x10

    OuterCount() {}

    int Slot1() override;                   // 0x0000000140087430
    void Destroy() override;                // 0x0000000140D5F7C0
    void DeleteThis() override;             // 0x0000000140087400
};
struct Owner_140D593E0;

// Makes an empty entry and hands it out.
// 0x0000000140D5D620
bool sub_0000000140D5D620(Owner_140D593E0* pOwner, SharedPtr<Outer>* pResult)
{
    OuterCount* const pCount = NewObject<OuterCount>();
    const SharedPtr<Outer> tMade(&pCount->tStorage.tOuter, pCount);
    Inner* const pInner = NewObject<Inner>();
    InnerCount* const pInnerCount = NewObject<InnerCount>(pInner);
    tMade.pObject->tInner.Set(pInner, pInnerCount);
    *pResult = tMade;
    return true;
}
