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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_00000001417325E0[];   // 0x00000001417325E0
extern const char g_0000000141732600[];   // 0x0000000141732600

// A shared pointer's reference counts.
struct RefCount_14146E0A0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline RefCount_14146E0A0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
    void Destroy() { (*(void (***)(RefCount_14146E0A0*))this)[2](this); }
    void DeleteThis() { (*(void (***)(RefCount_14146E0A0*))this)[3](this); }
};

// The object the shared pointer holds: only its vtable.
struct Handler_14146E0A0
{
    const void* pVtbl;                      // 0x00
    __forceinline Handler_14146E0A0() { pVtbl = g_00000001417325E0; }
};

// The control block with the object in place.
struct Control_14146E0A0 : RefCount_14146E0A0
{
    Handler_14146E0A0 tObject;              // 0x10

    __forceinline Control_14146E0A0() : RefCount_14146E0A0(g_0000000141645AF8) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A plain copy of a shared pointer's two words, passed by value.
struct HandlerRef_14146E0A0
{
    Handler_14146E0A0* pObject;             // 0x00
    RefCount_14146E0A0* pRep;               // 0x08
};

// A shared pointer: the object and its control block.
struct Shared_14146E0A0
{
    Handler_14146E0A0* pObject;             // 0x00
    RefCount_14146E0A0* pRep;               // 0x08

    __forceinline HandlerRef_14146E0A0 Ref() const { return HandlerRef_14146E0A0{ pObject, pRep }; }
    __forceinline ~Shared_14146E0A0()
    {
        RefCount_14146E0A0* pRepCopy = pRep;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRepCopy->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRepCopy->DeleteThis();
            }
        }
    }
};

// Holds the control block's reference while the handler is handed on.
struct Holder_14146E0A0
{
    Control_14146E0A0* pControl;

    __forceinline explicit Holder_14146E0A0(Control_14146E0A0* p) : pControl(p) {}
    __forceinline HandlerRef_14146E0A0 Ref() const { return HandlerRef_14146E0A0{ &pControl->tObject, pControl }; }
    __forceinline ~Holder_14146E0A0()
    {
        RefCount_14146E0A0* pRepCopy = pControl;
        if (pRepCopy)
        {
            if (_InterlockedExchangeAdd(&pRepCopy->nUses, -1) == 1)
            {
                pRepCopy->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRepCopy->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRepCopy->DeleteThis();
            }
        }
    }
};

__forceinline Shared_14146E0A0 MakeHandler_14146E0A0()
{
    Control_14146E0A0* pControl = new Control_14146E0A0();
    Shared_14146E0A0 tShared;
    tShared.pObject = &pControl->tObject;
    tShared.pRep = pControl;
    return tShared;
}

struct Base_141480430
{
    const void* pVtbl;                      // 0x00

    Base_141480430(void* pFirst, void* pSecond, void* pThird, void* pFourth, HandlerRef_14146E0A0 tHandler);   // 0x0000000141480430
};

struct Derived_14146E0A0 : Base_141480430
{
    Derived_14146E0A0(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

// Builds the base with a new default handler, then takes this class's vtable.
// 0x000000014146E0A0
Derived_14146E0A0::Derived_14146E0A0(void* pFirst, void* pSecond, void* pThird, void* pFourth)
    : Base_141480430(pFirst, pSecond, pThird, pFourth, Holder_14146E0A0(new Control_14146E0A0()).Ref())
{
    pVtbl = g_0000000141732600;
}
