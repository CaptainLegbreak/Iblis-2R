struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416A3F60[];   // 0x00000001416A3F60
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_141365E80
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141365E80()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x38 bytes.
struct Message_141365E80
{
    const void* pVtbl;                         // 0x00
    LiteString_141365E80 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34

    Message_141365E80()
    {
        SharedCtor();
        pVtbl = g_00000001416A3F60;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the message in place.
struct RefCountObj_141365E80
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_141365E80 tObject; };   // 0x10

    RefCountObj_141365E80()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        tObject.Message_141365E80::Message_141365E80();
    }
};
struct SharedPtr_141365E80
{
    void* pObject;
    RefCountObj_141365E80* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x0000000141365E80
SharedPtr_141365E80 sub_0000000141365E80()
{
    void* pMemory = GetAllocator()->Allocate(0x48, 0x10);
    RefCountObj_141365E80* pRep = new (pMemory) RefCountObj_141365E80;
    SharedPtr_141365E80 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
