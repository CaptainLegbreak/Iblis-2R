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

extern void* g_00000001417CAF78[];   // 0x00000001417CAF78
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1411709F0
{
    void* pFields;
    UnknownFieldSet_1411709F0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x28 bytes.
struct Message_1411709F0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1411709F0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    unsigned char pad18[0x8];
    unsigned int n20;
    unsigned char pad24[0x4];

    Message_1411709F0()
        : pVtbl((const char*)g_00000001417CAF78)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1411709F0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x1C];
    Message_1411709F0* pSub;   // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001411709F0
Message_1411709F0* sub_00000001411709F0(Owner_1411709F0* pThis)
{
    pThis->nHasBits |= 0x40;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1411709F0;
    return pThis->pSub;
}
