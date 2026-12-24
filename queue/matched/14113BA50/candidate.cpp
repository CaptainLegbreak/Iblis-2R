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

extern const char g_00000001417EDC88[];   // 0x00000001417EDC88
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_14113BA50
{
    void* pFields;
    UnknownFieldSet_14113BA50() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_14113BA50
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14113BA50 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    ProtoString_1413B9650* p18;
    ProtoString_1413B9650* p20;
    ProtoString_1413B9650* p28;
    ProtoString_1413B9650* p30;
    unsigned char pad38[0x8];
    unsigned int n40;
    unsigned char pad44[0x4];

    Message_14113BA50()
        : pVtbl(g_00000001417EDC88)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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

struct Owner_14113BA50
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x1C];
    Message_14113BA50* pSub;   // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x000000014113BA50
Message_14113BA50* sub_000000014113BA50(Owner_14113BA50* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_14113BA50;
    return pThis->pSub;
}
