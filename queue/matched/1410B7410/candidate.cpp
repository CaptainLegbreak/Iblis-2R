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

extern const char g_0000000141700658[];   // 0x0000000141700658
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1410B7410
{
    void* pFields;
    UnknownFieldSet_1410B7410() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_1410B7410
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1410B7410 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_14132B2C0* p18;
    ProtoString_14132B2C0* p20;
    ProtoString_14132B2C0* p28;
    ProtoString_14132B2C0* p30;
    unsigned char pad38[0x8];
    unsigned int n40;
    unsigned char pad44[0x4];

    Message_1410B7410()
        : pVtbl(g_0000000141700658)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p18 = pEmpty;
        p20 = pEmpty;
        p28 = pEmpty;
        p30 = pEmpty;
        n40 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1410B7410
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x1C];
    Message_1410B7410* pSub;   // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001410B7410
Message_1410B7410* sub_00000001410B7410(Owner_1410B7410* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1410B7410;
    return pThis->pSub;
}
