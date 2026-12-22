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
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern const char g_000000014178D6F0[];   // 0x000000014178D6F0
extern const char g_000000014178DB00[];   // 0x000000014178DB00

// The object is value-initialised: everything after its vtable is zeroed before the member initialisers run.
struct Object_140C27070
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    long long nTimeout;                     // 0x20 (45 s in ns)
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    bool b48;                               // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    bool b60;                               // 0x60
    Object_140C27070()
    {
        memset(&p08, 0, 0x60);
        p08 = 0;
        p10 = 0;
        nTimeout = 45000000000ll;
        n18 = 0;
        p28 = 0;
        pVtbl = g_000000014178DB00;
        p30 = 0;
        p38 = 0;
        p40 = 0;
        b48 = 0;
        p50 = 0;
        p58 = 0;
        b60 = 0;
    }
};
struct RefCountObj_140C27070
{
    const void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
    union { Object_140C27070 tObject; };
    RefCountObj_140C27070()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_000000014178D6F0;
        tObject.Object_140C27070::Object_140C27070();
    }
};
struct SharedPtr_140C27070 { void* pObject; RefCountObj_140C27070* pRep; };

// make_shared for the object: one allocation for the counts and the object.
// 0x0000000140C27070
SharedPtr_140C27070 sub_0000000140C27070()
{
    void* pMemory = GetAllocator()->Allocate(0x78, 0x10);
    RefCountObj_140C27070* pRep = new (pMemory) RefCountObj_140C27070;
    SharedPtr_140C27070 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
