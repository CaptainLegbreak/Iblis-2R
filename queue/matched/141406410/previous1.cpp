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
struct D2Message14140D830Strc;
void* sub_000000014140D830(D2Message14140D830Strc* pObject);   // 0x000000014140D830

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_141406410
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    unsigned char aStorage[0x48]; // 0x10

    RefCountObj_141406410()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        sub_000000014140D830((D2Message14140D830Strc*)aStorage);
    }
};

struct SharedPtr_141406410
{
    void* pObject;
    RefCountObj_141406410* pRep;
};

struct Factory_141406410
{
    SharedPtr_141406410 Create();
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x0000000141406410
SharedPtr_141406410 Factory_141406410::Create()
{
    void* pMemory = GetAllocator()->Alloc(0x58, 0x10);
    RefCountObj_141406410* pRep = new (pMemory) RefCountObj_141406410;
    SharedPtr_141406410 tResult;
    tResult.pRep = pRep;
    tResult.pObject = pRep->aStorage;
    return tResult;
}
