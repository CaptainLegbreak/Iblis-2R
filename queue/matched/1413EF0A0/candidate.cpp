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

extern const char g_0000000141808708[];   // 0x0000000141808708
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1413EF0A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413EF0A0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x58 bytes.
struct Message_1413EF0A0
{
    const void* pVtbl;                         // 0x00
    LiteString_1413EF0A0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* n38;
    void* n40;
    unsigned int n48;
    unsigned char pad4C[0x4];
    unsigned int n50;
    unsigned char pad54[0x4];

    Message_1413EF0A0()
        : pVtbl(g_0000000141808708)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        n38 = 0;
        n40 = 0;
        n48 = 0;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n50 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the message in place.
struct RefCountObj_1413EF0A0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_1413EF0A0 tObject; };   // 0x10

    RefCountObj_1413EF0A0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Message_1413EF0A0::Message_1413EF0A0();
    }
};
struct SharedPtr_1413EF0A0
{
    void* pObject;
    RefCountObj_1413EF0A0* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x00000001413EF0A0
SharedPtr_1413EF0A0 sub_00000001413EF0A0()
{
    void* pMemory = GetAllocator()->Allocate(0x68, 0x10);
    RefCountObj_1413EF0A0* pRep = new (pMemory) RefCountObj_1413EF0A0;
    SharedPtr_1413EF0A0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
