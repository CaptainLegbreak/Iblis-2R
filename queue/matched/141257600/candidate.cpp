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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417DC5D0[];   // 0x00000001417DC5D0
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141257600
{
    void* pFields;
    UnknownFieldSet_141257600() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_141257600_30
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_141257600_30()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x60 bytes.
struct Message_141257600
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141257600 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    void* n20;
    ProtoString_1413B9650* p28;
    Repeated_141257600_30 tRepeated30;   // 0x30
    void* n48;
    void* n50;
    unsigned int n58;
    unsigned char pad5C[0x4];

    Message_141257600()
        : pVtbl(g_00000001417DC5D0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

struct Owner_141257600
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_141257600* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141257600
Message_141257600* sub_0000000141257600(Owner_141257600* pThis)
{
    pThis->nHasBits |= 0x1;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141257600;
    return pThis->pSub;
}
