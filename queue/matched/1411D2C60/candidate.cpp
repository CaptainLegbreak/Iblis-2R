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

extern const char g_00000001416EF378[];   // 0x00000001416EF378
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1411D2C60
{
    void* pFields;
    UnknownFieldSet_1411D2C60() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_1411D2C60_30
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_1411D2C60_30()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x60 bytes.
struct Message_1411D2C60
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411D2C60 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    void* n20;
    ProtoString_14132B2C0* p28;
    Repeated_1411D2C60_30 tRepeated30;   // 0x30
    void* n48;
    void* n50;
    unsigned int n58;
    unsigned char pad5C[0x4];

    Message_1411D2C60()
        : pVtbl(g_00000001416EF378)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = pEmpty;
        n18 = 0;
        n20 = 0;
        n48 = 0;
        n58 = 0;
        n50 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1411D2C60
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_1411D2C60* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001411D2C60
Message_1411D2C60* sub_00000001411D2C60(Owner_1411D2C60* pThis)
{
    pThis->nHasBits |= 0x1;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1411D2C60;
    return pThis->pSub;
}
