#include <string.h>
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
struct InlineString16_0000000141333A80
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_0000000141333A80()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_00000001416A0D28[];   // 0x00000001416A0D28

struct Object_0000000141333A80
{
    void* pVtbl;                            // 0x00
    InlineString16_0000000141333A80 tName;  // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    int n60;                                // 0x60

    Object_0000000141333A80();   // 0x0000000141333A80
};


// Derives from the 0x141333A80 object and adds nothing; its vtable folded into the base's.
typedef Object_0000000141333A80 Object_1413273A0;

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place, value-initialised.
struct RefCountObj_1413273A0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_1413273A0 tObject; };   // 0x10

    RefCountObj_1413273A0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        tObject.Object_0000000141333A80::Object_0000000141333A80();
        tObject.pVtbl = (void*)g_00000001416A0D28;
    }
};

struct SharedPtr_1413273A0
{
    void* pObject;
    RefCountObj_1413273A0* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413273A0
SharedPtr_1413273A0 sub_00000001413273A0()
{
    void* pMemory = GetAllocator()->Alloc(0x78, 0x10);
    RefCountObj_1413273A0* pRep = new (pMemory) RefCountObj_1413273A0;
    SharedPtr_1413273A0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
