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

extern const char g_0000000141711E98[];   // 0x0000000141711E98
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
struct LiteString_141376830
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141376830()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x40 bytes.
struct Message_141376830
{
    const void* pVtbl;                         // 0x00
    LiteString_141376830 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* p38;                                 // 0x38

    Message_141376830()
    {
        SharedCtor();
        pVtbl = g_0000000141711E98;
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        p38 = 0;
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
struct RefCountObj_141376830
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_141376830 tObject; };   // 0x10

    RefCountObj_141376830()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        memset(&tObject, 0, sizeof(tObject));
        tObject.Message_141376830::Message_141376830();
    }
};
struct SharedPtr_141376830
{
    void* pObject;
    RefCountObj_141376830* pRep;
};

// make_shared: allocates the control block with the message inside it and returns the shared pointer.
// 0x0000000141376830
SharedPtr_141376830 sub_0000000141376830()
{
    void* pMemory = GetAllocator()->Allocate(0x50, 0x10);
    RefCountObj_141376830* pRep = new (pMemory) RefCountObj_141376830;
    SharedPtr_141376830 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
