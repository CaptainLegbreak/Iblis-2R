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
struct D2Message1413DD530Strc;
void* sub_00000001413DD530(D2Message1413DD530Strc* pObject);   // 0x00000001413DD530

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_1413E3A00
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    unsigned char aStorage[0x80]; // 0x10

    RefCountObj_1413E3A00()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        sub_00000001413DD530((D2Message1413DD530Strc*)aStorage);
    }
};

struct SharedPtr_1413E3A00
{
    void* pObject;
    RefCountObj_1413E3A00* pRep;
};

struct Factory_1413E3A00
{
    SharedPtr_1413E3A00 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x00000001413E3A00
SharedPtr_1413E3A00 Factory_1413E3A00::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x90, 0x10);
    RefCountObj_1413E3A00* pRep = new (pMemory) RefCountObj_1413E3A00;
    SharedPtr_1413E3A00 tResult;
    tResult.pRep = pRep;
    tResult.pObject = pRep->aStorage;
    return tResult;
}
