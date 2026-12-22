#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_0000000141748298[];   // 0x0000000141748298
extern const char g_0000000141748578[];   // 0x0000000141748578
extern const float g_0000000141659A28;   // 0x0000000141659A28

// A shared pointer's reference counts.
struct RefCount_14095C1A0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Destroy() { (*(void (***)(RefCount_14095C1A0*))this)[2](this); }
    void DeleteThis() { (*(void (***)(RefCount_14095C1A0*))this)[3](this); }

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long n = _InterlockedExchangeAdd(&nWeaks, -1);
            if (n - 1 == 0)
                DeleteThis();
        }
    }
};

// A shared pointer.
struct Shared_14095C1A0
{
    void* pObject;                          // 0x00
    RefCount_14095C1A0* pRep;               // 0x08

    Shared_14095C1A0() : pObject(nullptr), pRep(nullptr) {}
    Shared_14095C1A0(Shared_14095C1A0&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pRep = nullptr;
        o.pObject = nullptr;
    }
    ~Shared_14095C1A0()
    {
        if (pRep)
            pRep->Decref();
    }
};

// The base part of the object: its id and a few cleared fields.
struct NodeBase_14095C1A0
{
    const void* pVtbl;                      // 0x00
    unsigned long long nId;                 // 0x08
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    double fTime;                           // 0x28
    float fWeight;                          // 0x30

    __forceinline NodeBase_14095C1A0(const unsigned long long& rId)
        : nId(rId), pFirst(nullptr), pSecond(nullptr), pThird(nullptr), fTime(0.0), fWeight(g_0000000141659A28)
    {
        pVtbl = g_0000000141748298;
    }
};

// The object: the base part, a locked reference to the target and a mask.
struct Node_14095C1A0 : NodeBase_14095C1A0
{
    void* pTarget;                          // 0x38
    RefCount_14095C1A0* pTargetRep;         // 0x40
    int nMask;                              // 0x48

    __forceinline Node_14095C1A0(const unsigned long long& rId, Shared_14095C1A0 tTarget) : NodeBase_14095C1A0(rId)
    {
        pVtbl = g_0000000141748578;
        pTarget = tTarget.pObject;
        pTargetRep = tTarget.pRep;
        if (pTargetRep && !pTargetRep->IncrefNz())
            pTarget = nullptr;
        nMask = 0xFFFFF;
    }
};

// The control block with the object in place.
struct Control_14095C1A0 : RefCount_14095C1A0
{
    Node_14095C1A0 tObject;                 // 0x10

    __forceinline Control_14095C1A0(const unsigned long long& rId, Shared_14095C1A0 tTarget) : tObject(rId, static_cast<Shared_14095C1A0&&>(tTarget))
    {
        pVtbl = g_00000001417320F0;
        nUses = 1;
        nWeaks = 1;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct SharedNode_14095C1A0
{
    Node_14095C1A0* pObject;                // 0x00
    Control_14095C1A0* pControl;            // 0x08
};

// Makes a shared node for the id that holds a locked reference to the target.
// 0x000000014095C1A0
SharedNode_14095C1A0 sub_000000014095C1A0(Shared_14095C1A0&& tTarget, const unsigned long long& rId)
{
    Control_14095C1A0* pControl = new Control_14095C1A0(rId, static_cast<Shared_14095C1A0&&>(tTarget));
    SharedNode_14095C1A0 tResult;
    tResult.pObject = &pControl->tObject;
    tResult.pControl = pControl;
    return tResult;
}
