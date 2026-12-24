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

extern const char g_00000001416E1330[];   // 0x00000001416E1330
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141157D90
{
    void* pFields;
    UnknownFieldSet_141157D90() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_141157D90_30
{
    void* pElements;
    int n08;
    int n0C;
    Repeated_141157D90_30()
        : pElements(0), n08(0), n0C(0)
    {
    }
};

// A repeated field: its constructor zeroes it.
struct Repeated_141157D90_48
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_141157D90_48()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x68 bytes.
struct Message_141157D90
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141157D90 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    ProtoString_14132B2C0* p20;
    ProtoString_14132B2C0* p28;
    Repeated_141157D90_30 tRepeated30;   // 0x30
    unsigned char pad40[0x8];
    Repeated_141157D90_48 tRepeated48;   // 0x48
    void* n60;

    Message_141157D90()
        : pVtbl(g_00000001416E1330)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p20 = pEmpty;
        p28 = pEmpty;
        n18 = 0;
        n60 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141157D90
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x1C];
    Message_141157D90* pSub;   // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141157D90
Message_141157D90* sub_0000000141157D90(Owner_141157D90* pThis)
{
    pThis->nHasBits |= 0x8;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141157D90;
    return pThis->pSub;
}
