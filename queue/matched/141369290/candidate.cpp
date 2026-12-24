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

extern const char g_0000000141723578[];   // 0x0000000141723578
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
struct LiteString_141369290
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;
    char aBuffer[16];

    LiteString_141369290()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bInline = 1;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x70 bytes: four 8-byte fields and three strings.
struct Message_141369290
{
    const void* pVtbl;                         // 0x00
    LiteString_141369290 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    unsigned long long n38;                    // 0x38
    unsigned long long n40;                    // 0x40
    unsigned long long n48;                    // 0x48
    unsigned long long n50;                    // 0x50
    ProtoString_14132B2C0* p58;                // 0x58
    ProtoString_14132B2C0* p60;                // 0x60
    ProtoString_14132B2C0* p68;                // 0x68

    Message_141369290()
        : pVtbl(g_0000000141723578)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        p58 = pEmpty;
        p60 = pEmpty;
        p68 = pEmpty;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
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
struct RefCountObj_141369290
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_141369290 tObject; };   // 0x10

    RefCountObj_141369290()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Message_141369290::Message_141369290();
    }
};
struct SharedPtr_141369290
{
    void* pObject;
    RefCountObj_141369290* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x0000000141369290
SharedPtr_141369290 sub_0000000141369290()
{
    void* pMemory = GetAllocator()->Allocate(0x80, 0x10);
    RefCountObj_141369290* pRep = new (pMemory) RefCountObj_141369290;
    SharedPtr_141369290 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    return tResult;
}
