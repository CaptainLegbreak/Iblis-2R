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
struct Object_141350690
{
    unsigned char aBytes[0x68];
    Object_141350690();   // 0x0000000141350690
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141354EF0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_141350690 tObject; };   // 0x10

    RefCountObj_141354EF0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Object_141350690::Object_141350690();
    }
};

struct SharedPtr_141354EF0
{
    void* pObject;
    RefCountObj_141354EF0* pRep;
};

struct Factory_141354EF0
{
    SharedPtr_141354EF0 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x0000000141354EF0
SharedPtr_141354EF0 Factory_141354EF0::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x78, 0x10);
    RefCountObj_141354EF0* pRep = new (pMemory) RefCountObj_141354EF0;
    SharedPtr_141354EF0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
