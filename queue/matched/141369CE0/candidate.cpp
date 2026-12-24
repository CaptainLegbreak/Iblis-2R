struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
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
#include <cstring>
struct D2Message141420760Strc
{
    const void* pVTable;
    unsigned char aBytes[0x40];
};
void* sub_0000000141391940(D2Message141420760Strc* pObject);   // 0x0000000141391940
extern void* g_000000014171D158[];   // 0x000000014171D158

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141369CE0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    D2Message141420760Strc tObject;                       // 0x10

    RefCountObj_141369CE0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        sub_0000000141391940(&tObject);
        tObject.pVTable = g_000000014171D158;
    }
};

struct SharedPtr_141369CE0
{
    void* pObject;
    RefCountObj_141369CE0* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x0000000141369CE0
SharedPtr_141369CE0 sub_0000000141369CE0()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    RefCountObj_141369CE0* pRep = new (pMemory) RefCountObj_141369CE0;
    SharedPtr_141369CE0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
