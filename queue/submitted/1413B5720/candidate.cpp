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
struct InlineString16_00000001413C1E10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16_00000001413C1E10()
        : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

extern char g_000000014178E200[];   // 0x000000014178E200

struct Object_00000001413C1E10
{
    void* pVtbl;                            // 0x00
    InlineString16_00000001413C1E10 tName;  // 0x08
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    int n60;                                // 0x60

    Object_00000001413C1E10();   // 0x00000001413C1E10
};


// Derives from the 0x1413C1E10 object and adds nothing; its vtable folded into the base's.
typedef Object_00000001413C1E10 Object_1413B5720;

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place, value-initialised.
struct RefCountObj_1413B5720
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_1413B5720 tObject; };   // 0x10

    RefCountObj_1413B5720()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        memset(&tObject, 0, sizeof(tObject));
        tObject.Object_00000001413C1E10::Object_00000001413C1E10();
        tObject.pVtbl = (void*)g_000000014178E200;
    }
};

struct SharedPtr_1413B5720
{
    void* pObject;
    RefCountObj_1413B5720* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413B5720
SharedPtr_1413B5720 sub_00000001413B5720()
{
    void* pMemory = GetAllocator()->Alloc(0x78, 0x10);
    RefCountObj_1413B5720* pRep = new (pMemory) RefCountObj_1413B5720;
    SharedPtr_1413B5720 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
