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
extern const char g_000000014181F260[];   // 0x000000014181F260
extern const char g_000000014181F300[];   // 0x000000014181F300

// A shared pointer's reference counts.
struct RefCount_1414FC7F0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    __forceinline RefCount_1414FC7F0(const void* pTable) : nUses(1), nWeaks(1) { pVtbl = pTable; }
    void Destroy() { (*(void (***)(RefCount_1414FC7F0*))this)[2](this); }
    void DeleteThis() { (*(void (***)(RefCount_1414FC7F0*))this)[3](this); }
};

// The object the shared pointer holds: only its vtable.
struct Handler_1414FC7F0
{
    const void* pVtbl;                      // 0x00
    __forceinline Handler_1414FC7F0() { pVtbl = g_000000014181F260; }
};

// The control block with the object in place.
struct Control_1414FC7F0 : RefCount_1414FC7F0
{
    Handler_1414FC7F0 tObject;              // 0x10

    __forceinline Control_1414FC7F0() : RefCount_1414FC7F0(g_00000001417320F0) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// A plain copy of a shared pointer's two words, passed by value.
struct HandlerRef_1414FC7F0
{
    Handler_1414FC7F0* pObject;             // 0x00
    RefCount_1414FC7F0* pRep;               // 0x08
};

// A shared pointer: the object and its control block.
struct Shared_1414FC7F0
{
    Handler_1414FC7F0* pObject;             // 0x00
    RefCount_1414FC7F0* pRep;               // 0x08

    __forceinline HandlerRef_1414FC7F0 Ref() const { return HandlerRef_1414FC7F0{ pObject, pRep }; }
    __forceinline ~Shared_1414FC7F0()
    {
        RefCount_1414FC7F0* pRepCopy = pRep;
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
struct Holder_1414FC7F0
{
    Control_1414FC7F0* pControl;

    __forceinline explicit Holder_1414FC7F0(Control_1414FC7F0* p) : pControl(p) {}
    __forceinline HandlerRef_1414FC7F0 Ref() const { return HandlerRef_1414FC7F0{ &pControl->tObject, pControl }; }
    __forceinline ~Holder_1414FC7F0()
    {
        RefCount_1414FC7F0* pRepCopy = pControl;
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

__forceinline Shared_1414FC7F0 MakeHandler_1414FC7F0()
{
    Control_1414FC7F0* pControl = new Control_1414FC7F0();
    Shared_1414FC7F0 tShared;
    tShared.pObject = &pControl->tObject;
    tShared.pRep = pControl;
    return tShared;
}

struct Base_14150EA70
{
    const void* pVtbl;                      // 0x00

    Base_14150EA70(void* pFirst, void* pSecond, void* pThird, void* pFourth, HandlerRef_1414FC7F0 tHandler);   // 0x000000014150EA70
};

struct Derived_1414FC7F0 : Base_14150EA70
{
    Derived_1414FC7F0(void* pFirst, void* pSecond, void* pThird, void* pFourth);
};

// Builds the base with a new default handler, then takes this class's vtable.
// 0x00000001414FC7F0
Derived_1414FC7F0::Derived_1414FC7F0(void* pFirst, void* pSecond, void* pThird, void* pFourth)
    : Base_14150EA70(pFirst, pSecond, pThird, pFourth, Holder_1414FC7F0(new Control_1414FC7F0()).Ref())
{
    pVtbl = g_000000014181F300;
}
