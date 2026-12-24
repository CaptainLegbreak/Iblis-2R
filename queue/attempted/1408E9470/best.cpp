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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_000000014165B6A8[];   // 0x000000014165B6A8
extern const char g_000000014165B988[];   // 0x000000014165B988
extern const float g_0000000141577C68;   // 0x0000000141577C68

// A shared pointer's reference counts.
struct RefCount_1408E9470
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Destroy() { (*(void (***)(RefCount_1408E9470*))this)[2](this); }
    void DeleteThis() { (*(void (***)(RefCount_1408E9470*))this)[3](this); }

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
struct Shared_1408E9470
{
    void* pObject;                          // 0x00
    RefCount_1408E9470* pRep;               // 0x08

    Shared_1408E9470() : pObject(nullptr), pRep(nullptr) {}
    Shared_1408E9470(Shared_1408E9470&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pRep = nullptr;
        o.pObject = nullptr;
    }
    ~Shared_1408E9470()
    {
        if (pRep)
            pRep->Decref();
    }
};

// The base part of the object: its id and a few cleared fields.
struct NodeBase_1408E9470
{
    const void* pVtbl;                      // 0x00
    unsigned long long nId;                 // 0x08
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    void* pThird;                           // 0x20
    double fTime;                           // 0x28
    float fWeight;                          // 0x30

    __forceinline NodeBase_1408E9470(const unsigned long long& rId)
        : nId(rId), pFirst(nullptr), pSecond(nullptr), pThird(nullptr), fTime(0.0), fWeight(g_0000000141577C68)
    {
        pVtbl = g_000000014165B6A8;
    }
};

// The object: the base part, a locked reference to the target and a mask.
struct Node_1408E9470 : NodeBase_1408E9470
{
    void* pTarget;                          // 0x38
    RefCount_1408E9470* pTargetRep;         // 0x40
    int nMask;                              // 0x48

    __forceinline Node_1408E9470(const unsigned long long& rId, Shared_1408E9470 tTarget) : NodeBase_1408E9470(rId)
    {
        pVtbl = g_000000014165B988;
        pTarget = tTarget.pObject;
        pTargetRep = tTarget.pRep;
        if (pTargetRep && !pTargetRep->IncrefNz())
            pTarget = nullptr;
        nMask = 0xFFFFF;
    }
};

// The control block with the object in place.
struct Control_1408E9470 : RefCount_1408E9470
{
    Node_1408E9470 tObject;                 // 0x10

    __forceinline Control_1408E9470(const unsigned long long& rId, Shared_1408E9470 tTarget) : tObject(rId, static_cast<Shared_1408E9470&&>(tTarget))
    {
        pVtbl = g_0000000141645AF8;
        nUses = 1;
        nWeaks = 1;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct SharedNode_1408E9470
{
    Node_1408E9470* pObject;                // 0x00
    Control_1408E9470* pControl;            // 0x08
};

// Makes a shared node for the id that holds a locked reference to the target.
// 0x00000001408E9470
SharedNode_1408E9470 sub_00000001408E9470(Shared_1408E9470&& tTarget, const unsigned long long& rId)
{
    Control_1408E9470* pControl = new Control_1408E9470(rId, static_cast<Shared_1408E9470&&>(tTarget));
    SharedNode_1408E9470 tResult;
    tResult.pObject = &pControl->tObject;
    tResult.pControl = pControl;
    return tResult;
}
