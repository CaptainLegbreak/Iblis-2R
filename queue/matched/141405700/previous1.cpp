struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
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
#include <cstring>
struct D2Message14140D830Strc
{
    const void* pVTable;
    unsigned char aBytes[0x40];
};
void* sub_00000001414094D0(D2Message14140D830Strc* pObject);   // 0x00000001414094D0
extern void* g_00000001417FF1F0[];   // 0x00000001417FF1F0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141405700
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    D2Message14140D830Strc tObject;                       // 0x10

    RefCountObj_141405700()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        memset(&tObject, 0, sizeof(tObject));
        sub_00000001414094D0(&tObject);
        tObject.pVTable = g_00000001417FF1F0;
    }
};

struct SharedPtr_141405700
{
    void* pObject;
    RefCountObj_141405700* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x0000000141405700
SharedPtr_141405700 sub_0000000141405700()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    RefCountObj_141405700* pRep = new (pMemory) RefCountObj_141405700;
    SharedPtr_141405700 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
