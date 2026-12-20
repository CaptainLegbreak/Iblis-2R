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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_00000001417E1380[];   // 0x00000001417E1380
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_141226560
{
    void* pFields;
    UnknownFieldSet_141226560() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x30 bytes: two strings and two 32-bit fields.
struct Message_141226560
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_141226560 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    int n18;                                   // 0x18
    int n1C;                                   // 0x1C
    ProtoString_1413B9650* p20;                // 0x20
    ProtoString_1413B9650* p28;                // 0x28

    Message_141226560()
        : pVtbl(g_00000001417E1380)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        p20 = pEmpty;
        p28 = pEmpty;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141226560
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_141226560* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141226560
Message_141226560* sub_0000000141226560(Owner_141226560* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141226560;
    return pThis->pSub;
}
