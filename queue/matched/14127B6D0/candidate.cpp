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

extern void* g_00000001417EC988[];   // 0x00000001417EC988
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_14127B6D0
{
    void* pFields;
    UnknownFieldSet_14127B6D0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x28 bytes.
struct Message_14127B6D0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14127B6D0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    unsigned char pad18[0x8];
    unsigned int n20;
    unsigned char pad24[0x4];

    Message_14127B6D0()
        : pVtbl((const char*)g_00000001417EC988)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14127B6D0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_14127B6D0* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x000000014127B6D0
Message_14127B6D0* sub_000000014127B6D0(Owner_14127B6D0* pThis)
{
    pThis->nHasBits |= 0x1;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_14127B6D0;
    return pThis->pSub;
}
