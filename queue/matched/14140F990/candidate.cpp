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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417320F0[];   // 0x00000001417320F0
struct Object_141410830;
struct D2Message141410650Strc;
void* sub_0000000141410650(D2Message141410650Strc* pObject);   // 0x0000000141410650

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_14140F990
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    unsigned char aStorage[0x48]; // 0x10

    RefCountObj_14140F990()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        ((Object_141410830*)sub_0000000141410650((D2Message141410650Strc*)aStorage));
    }
};

struct SharedPtr_14140F990
{
    void* pObject;
    RefCountObj_14140F990* pRep;
};

struct Factory_14140F990
{
    SharedPtr_14140F990 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x000000014140F990
SharedPtr_14140F990 Factory_14140F990::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    RefCountObj_14140F990* pRep = new (pMemory) RefCountObj_14140F990;
    SharedPtr_14140F990 tResult;
    tResult.pRep = pRep;
    tResult.pObject = pRep->aStorage;
    return tResult;
}
