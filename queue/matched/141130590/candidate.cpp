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

extern const char g_0000000141703730[];   // 0x0000000141703730
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141130590
{
    void* pFields;
    UnknownFieldSet_141130590() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x60 bytes.
struct Message_141130590
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141130590 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    ProtoString_14132B2C0* p20;
    void* n28;
    void* n30;
    void* n38;
    unsigned int n40;
    unsigned char n44;
    unsigned char pad45[0x3];
    void* n48;
    void* n50;
    ProtoString_14132B2C0* p58;

    Message_141130590()
        : pVtbl(g_0000000141703730)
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
        p58 = pEmpty;
        n18 = 0;
        n28 = 0;
        n30 = 0;
        n40 = 0;
        n38 = 0;
        n48 = 0;
        n50 = 0;
        n44 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141130590
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0xC];
    Message_141130590* pSub;   // 0x20
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141130590
Message_141130590* sub_0000000141130590(Owner_141130590* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141130590;
    return pThis->pSub;
}
