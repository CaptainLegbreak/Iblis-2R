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
struct Object_1413CFF30
{
    unsigned char aBytes[0x50];
    Object_1413CFF30();   // 0x00000001413CFF30
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1413FE6B0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_1413CFF30 tObject; };   // 0x10

    RefCountObj_1413FE6B0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_1413CFF30::Object_1413CFF30();
    }
};

struct SharedPtr_1413FE6B0
{
    void* pObject;
    RefCountObj_1413FE6B0* pRep;
};

struct Factory_1413FE6B0
{
    SharedPtr_1413FE6B0 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413FE6B0
SharedPtr_1413FE6B0 Factory_1413FE6B0::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x60, 0x10);
    RefCountObj_1413FE6B0* pRep = new (pMemory) RefCountObj_1413FE6B0;
    SharedPtr_1413FE6B0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
