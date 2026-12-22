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

extern const char g_00000001417187A8[];   // 0x00000001417187A8
extern const char g_0000000141718888[];   // 0x0000000141718888

// A shared pointer's reference counts.
struct RefCount_1400835E0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline RefCount_1400835E0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
    void Destroy() { (*(void (***)(RefCount_1400835E0*))this)[2](this); }
    void DeleteThis() { (*(void (***)(RefCount_1400835E0*))this)[3](this); }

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
struct Service_1400835E0
{
    const void* pVtbl;                      // 0x00
    __forceinline Service_1400835E0() { pVtbl = g_0000000141718888; }
};

// The control block with the object in place.
struct Control_1400835E0 : RefCount_1400835E0
{
    Service_1400835E0 tObject;              // 0x10

    __forceinline Control_1400835E0() : RefCount_1400835E0(g_00000001417187A8) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A reference: copies take a new use only while the object is alive.
struct Ref_1400835E0
{
    Service_1400835E0* pObject;             // 0x00
    RefCount_1400835E0* pRep;               // 0x08

    __forceinline Ref_1400835E0(Service_1400835E0* p, RefCount_1400835E0* pR) : pObject(p), pRep(pR) {}
    __forceinline explicit Ref_1400835E0(Control_1400835E0* p);
    __forceinline Ref_1400835E0(const Ref_1400835E0& o) : pObject(o.pObject), pRep(o.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    __forceinline Ref_1400835E0(Ref_1400835E0&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
    __forceinline Ref_1400835E0& operator=(Ref_1400835E0&& o)
    {
        pObject = o.pObject;
        RefCount_1400835E0* pOld = pRep;
        pRep = o.pRep;
        o.pObject = nullptr;
        o.pRep = nullptr;
        if (pOld)
            pOld->Decref();
        return *this;
    }
    __forceinline ~Ref_1400835E0()
    {
        if (pRep)
            pRep->Decref();
    }
};

__forceinline Ref_1400835E0::Ref_1400835E0(Control_1400835E0* p) : pObject(&p->tObject), pRep(p) {}

extern Ref_1400835E0 g_0000000141E15418;   // 0x0000000141E15418

// Creates the service and installs it as the current one.
// 0x00000001400835E0
void sub_00000001400835E0()
{
    Control_1400835E0* pControl = (Control_1400835E0*)GetAllocator()->Allocate(sizeof(Control_1400835E0), 0x10);
    if (pControl)
        ::new (pControl) Control_1400835E0();
    Ref_1400835E0 tCreated(pControl);
    Ref_1400835E0 tService(tCreated);
    g_0000000141E15418 = Ref_1400835E0(tService);
}
