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

extern const char g_00000001417ECC38[];   // 0x00000001417ECC38
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_14127B500
{
    void* pFields;
    UnknownFieldSet_14127B500() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x38 bytes.
struct Message_14127B500
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14127B500 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    void* n20;
    ProtoString_1413B9650* p28;
    unsigned int n30;
    unsigned char pad34[0x4];

    Message_14127B500()
        : pVtbl(g_00000001417ECC38)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = pEmpty;
        n18 = 0;
        n20 = 0;
        n30 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14127B500
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_14127B500* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x000000014127B500
Message_14127B500* sub_000000014127B500(Owner_14127B500* pThis)
{
    pThis->nHasBits |= 0x1;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_14127B500;
    return pThis->pSub;
}
