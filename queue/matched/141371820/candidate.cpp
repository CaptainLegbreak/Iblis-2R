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
struct D2Message1413FF0E0Strc
{
    const void* pVTable;
    unsigned char aBytes[0x40];
};
void* sub_00000001413702E0(D2Message1413FF0E0Strc* pObject);   // 0x00000001413702E0
extern void* g_0000000141711BF0[];   // 0x0000000141711BF0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141371820
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    D2Message1413FF0E0Strc tObject;                       // 0x10

    RefCountObj_141371820()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        sub_00000001413702E0(&tObject);
        tObject.pVTable = g_0000000141711BF0;
    }
};

struct SharedPtr_141371820
{
    void* pObject;
    RefCountObj_141371820* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x0000000141371820
SharedPtr_141371820 sub_0000000141371820()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    RefCountObj_141371820* pRep = new (pMemory) RefCountObj_141371820;
    SharedPtr_141371820 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
