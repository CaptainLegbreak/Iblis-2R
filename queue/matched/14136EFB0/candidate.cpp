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
extern const char g_00000001417197E0[];   // 0x00000001417197E0

// A string with an inline buffer; the top bit of the capacity marks the inline storage.
struct String_14136EFB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18

    String_14136EFB0()
    {
        nSize = 0;
        pData = szBuffer;
        nCapacity = 0x800000000000000fULL;
        *pData = 0;
    }
};

struct Message_14133A360;

struct Message_14133A360
{
    void SharedCtor();   // 0x000000014133A360
    Message_14133A360() : pVtbl(g_00000001417197E0)
    {
        p68 = 0;
        p70 = 0;
        n78 = 0;
        this->SharedCtor();
    }

    const void* pVtbl;                      // 0x00
    String_14136EFB0 tName;                 // 0x08
    char pad30[0x38];
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    char pad7C[0x24];
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct RefCountObj_14136EFB0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_14133A360 tObject; };   // 0x10

    RefCountObj_14136EFB0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Message_14133A360::Message_14133A360();
    }
};

struct SharedPtr_14136EFB0
{
    Message_14133A360* pObject;
    RefCountObj_14136EFB0* pRep;
};

// make_shared: allocates the control block with the object inside it and returns the shared pointer.
// 0x000000014136EFB0
SharedPtr_14136EFB0 sub_000000014136EFB0()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(RefCountObj_14136EFB0), 0x10);
    RefCountObj_14136EFB0* pRep = new (pMemory) RefCountObj_14136EFB0;
    SharedPtr_14136EFB0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
