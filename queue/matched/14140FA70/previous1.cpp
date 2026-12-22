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
struct Object_141411B60
{
    unsigned char aBytes[0x58];
    Object_141411B60();   // 0x0000000141411B60
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_14140FA70
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Object_141411B60 tObject; };   // 0x10

    RefCountObj_14140FA70()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_141411B60::Object_141411B60();
    }
};

struct SharedPtr_14140FA70
{
    void* pObject;
    RefCountObj_14140FA70* pRep;
};

struct Factory_14140FA70
{
    SharedPtr_14140FA70 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x000000014140FA70
SharedPtr_14140FA70 Factory_14140FA70::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x68, 0x10);
    RefCountObj_14140FA70* pRep = new (pMemory) RefCountObj_14140FA70;
    SharedPtr_14140FA70 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
