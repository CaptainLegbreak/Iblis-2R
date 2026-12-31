#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

// A shared object's reference counts.
struct __declspec(novtable) RefCount_140CD2BA0
{
    RefCount_140CD2BA0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const int nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct sub_0000000140CD3FC0_Hooks;
struct WeakHooks_140CD2BA0
{
    sub_0000000140CD3FC0_Hooks* pObject;    // 0x00
    RefCount_140CD2BA0* pRep;               // 0x08

    WeakHooks_140CD2BA0() : pObject(nullptr), pRep(nullptr) {}
    WeakHooks_140CD2BA0(sub_0000000140CD3FC0_Hooks* p, RefCount_140CD2BA0* r) : pObject(p), pRep(r)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~WeakHooks_140CD2BA0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
    void Swap(WeakHooks_140CD2BA0& t)
    {
        sub_0000000140CD3FC0_Hooks* const p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140CD2BA0* const r = pRep;
        pRep = t.pRep;
        t.pRep = r;
    }
};
// Keeps a weak reference to the object it is part of.
struct EnableShared_140CD2BA0
{
    WeakHooks_140CD2BA0 tSelf;              // 0x00
};
struct Counts_140CD2BA0
{
    int a[8];
    Counts_140CD2BA0() : a{ 1, 1, 1, 1, 1, 1, 1, 1 } {}
};
struct Array_140CD2BA0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
    Array_140CD2BA0() : pData(nullptr), nCount(0), nCapacity(0) {}
};
struct Pointer_140CD2BA0
{
    void* p;                                // 0x00
    Pointer_140CD2BA0() { p = nullptr; }
};
struct Map_140CD2BA0
{
    unsigned long long nBuckets;            // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18
    Map_140CD2BA0() { nBuckets = 8; nCount = 0; pBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct Rect_140CD2BA0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};
struct __declspec(novtable) Listener_140CD2BA0
{
    virtual void* DeleteListener(unsigned int nFlags) = 0;
    EnableShared_140CD2BA0 tShared;         // 0x08
};
struct __declspec(novtable) IHooks_140CD2BA0
{
    virtual void* DeleteHooks(unsigned int nFlags) = 0;
};
struct __declspec(novtable) EnableBase_140CD2BA0 : IHooks_140CD2BA0, EnableShared_140CD2BA0 {};
struct __declspec(novtable) HooksBase_140CD2BA0 : EnableBase_140CD2BA0
{
    __forceinline HooksBase_140CD2BA0() {}
    void* p18;                              // 0x18
    bool bEnabled;                          // 0x20
    int n24;                                // 0x24
    Counts_140CD2BA0 tCounts;               // 0x28
    int n48;                                // 0x48
    Pointer_140CD2BA0 t50;                  // 0x50
    Array_140CD2BA0 tItems;                 // 0x58
    Map_140CD2BA0 tMap;                     // 0x70
    void* p90;                              // 0x90
    int n98;                                // 0x98
    Rect_140CD2BA0 t9C;                     // 0x9C
    int nAC;                                // 0xAC
};
extern sub_0000000140CD3FC0_Hooks* g_0000000141E759B8;   // 0x0000000141E759B8
struct sub_0000000140CD3FC0_Hooks : HooksBase_140CD2BA0, Listener_140CD2BA0   // vtable 0x00000001416B5398
{
    void* DeleteHooks(unsigned int nFlags) override;   // 0x0000000140CD4470
    void* DeleteListener(unsigned int nFlags) override;   // 0x0000000140CDC0D0
    void* pC8;                              // 0xC8
    void* pfnNotify;                              // 0xD0
    void* pD8;                        // 0xD8
    void* pE0;                              // 0xE0
    void* pE8;                              // 0xE8
    void* pF0;                              // 0xF0
    void* aF8[12];                          // 0xF8
    Array_140CD2BA0 t158;                   // 0x158
    __forceinline sub_0000000140CD3FC0_Hooks()
    {
        p90 = nullptr;
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: a loop without code; it keeps the two table pointers behind the members' stores
        nAC = 0xFFD;
        pC8 = nullptr;
        p18 = nullptr;
        bEnabled = false;
        n98 = -1;
        n24 = -1;
        n48 = -1;
        for (int i = 0; i < 12; ++i)
            aF8[i] = nullptr;
        pD8 = nullptr;
        pE0 = nullptr;
        pE8 = nullptr;
        pfnNotify = nullptr;
        pF0 = nullptr;
        g_0000000141E759B8 = this;
        t9C = Rect_140CD2BA0();
    }
};
struct Block_140CD2BA0 : RefCount_140CD2BA0   // vtable 0x0000000141645AF8
{
    __forceinline Block_140CD2BA0() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    sub_0000000140CD3FC0_Hooks tHooks;      // 0x10
};
struct SharedHooks_140CD2BA0
{
    sub_0000000140CD3FC0_Hooks* pObject;    // 0x00
    RefCount_140CD2BA0* pRep;               // 0x08

    SharedHooks_140CD2BA0(sub_0000000140CD3FC0_Hooks* p, RefCount_140CD2BA0* r) : pObject(p), pRep(r) {}
    SharedHooks_140CD2BA0(SharedHooks_140CD2BA0&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    ~SharedHooks_140CD2BA0() {}
};

inline void SetSelf(sub_0000000140CD3FC0_Hooks* p, RefCount_140CD2BA0* r)
{
    EnableShared_140CD2BA0* const pShared = static_cast<EnableShared_140CD2BA0*>(p);
    if (pShared)
        WeakHooks_140CD2BA0(p, r).Swap(pShared->tSelf);
}

// Makes the shared object that every hook goes through, keeps it as the current one and lets it know its own reference.
// 0x0000000140CD2BA0
SharedHooks_140CD2BA0 sub_0000000140CD2BA0()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_140CD2BA0), 16);
    Block_140CD2BA0* const pBlock = pMemory ? new (pMemory) Block_140CD2BA0() : nullptr;
    SharedHooks_140CD2BA0 tHooks(&pBlock->tHooks, pBlock);
    SetSelf(&pBlock->tHooks, pBlock);
    return tHooks;
}
