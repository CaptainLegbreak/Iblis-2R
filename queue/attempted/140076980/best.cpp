#include <new>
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

extern const char g_000000014162C020[];   // 0x000000014162C020
extern const char g_000000014162BF70[];   // 0x000000014162BF70

// A shared pointer's reference counts.
struct RefCount_140076980
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline RefCount_140076980(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
    void Destroy() { (*(void (***)(RefCount_140076980*))this)[2](this); }
    void DeleteThis() { (*(void (***)(RefCount_140076980*))this)[3](this); }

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

// The shared object: only its vtable.
struct Service_140076980
{
    const void* pVtbl;                      // 0x00
    __forceinline Service_140076980() { pVtbl = g_000000014162BF70; }
};

// The control block with the object in place.
struct Control_140076980 : RefCount_140076980
{
    Service_140076980 tObject;              // 0x10

    __forceinline Control_140076980() : RefCount_140076980(g_000000014162C020) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A reference: copies take a new use only while the object is alive.
struct Ref_140076980
{
    Service_140076980* pObject;             // 0x00
    RefCount_140076980* pRep;               // 0x08

    __forceinline Ref_140076980(Service_140076980* p, RefCount_140076980* pR) : pObject(p), pRep(pR) {}
    __forceinline explicit Ref_140076980(Control_140076980* p);
    __forceinline Ref_140076980(const Ref_140076980& o) : pObject(o.pObject), pRep(o.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    __forceinline Ref_140076980(Ref_140076980&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
    __forceinline Ref_140076980& operator=(Ref_140076980&& o)
    {
        pObject = o.pObject;
        RefCount_140076980* pOld = pRep;
        pRep = o.pRep;
        o.pObject = nullptr;
        o.pRep = nullptr;
        if (pOld)
            pOld->Decref();
        return *this;
    }
    __forceinline ~Ref_140076980()
    {
        if (pRep)
            pRep->Decref();
    }
};

__forceinline Ref_140076980::Ref_140076980(Control_140076980* p) : pObject(&p->tObject), pRep(p) {}

extern Ref_140076980 g_0000000141D261A8;   // 0x0000000141D261A8

// Creates the service and installs it as the current one.
// 0x0000000140076980
void sub_0000000140076980()
{
    Control_140076980* pControl = (Control_140076980*)GetAllocator()->Allocate(sizeof(Control_140076980), 0x10);
    if (pControl)
        ::new (pControl) Control_140076980();
    Ref_140076980 tCreated(pControl);
    Ref_140076980 tService(tCreated);
    g_0000000141D261A8 = Ref_140076980(tService);
}
