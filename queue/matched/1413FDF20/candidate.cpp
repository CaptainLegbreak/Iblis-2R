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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001418063E0[];   // 0x00000001418063E0
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1413FDF20
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413FDF20()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x40 bytes.
struct Message_1413FDF20
{
    const void* pVtbl;                         // 0x00
    LiteString_1413FDF20 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* n38;

    Message_1413FDF20()
        : pVtbl(g_00000001418063E0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n38 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the message in place.
struct RefCountObj_1413FDF20
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_1413FDF20 tObject; };   // 0x10

    RefCountObj_1413FDF20()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Message_1413FDF20::Message_1413FDF20();
    }
};
struct SharedPtr_1413FDF20
{
    void* pObject;
    RefCountObj_1413FDF20* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x00000001413FDF20
SharedPtr_1413FDF20 sub_00000001413FDF20()
{
    void* pMemory = GetAllocator()->Allocate(0x50, 0x10);
    RefCountObj_1413FDF20* pRep = new (pMemory) RefCountObj_1413FDF20;
    SharedPtr_1413FDF20 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
