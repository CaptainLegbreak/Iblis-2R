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

extern const char g_00000001417EDB58[];   // 0x00000001417EDB58
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_14128ABD0
{
    void* pFields;
    UnknownFieldSet_14128ABD0() : pFields(nullptr) {}
};

// A repeated field: its constructor zeroes it.
struct Repeated_14128ABD0_20
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_14128ABD0_20()
        : pElements(0), n08(0), n0C(0), n10(0)
    {
    }
};

// A generated protobuf (2.x) message, 0x58 bytes.
struct Message_14128ABD0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_14128ABD0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    void* n18;
    Repeated_14128ABD0_20 tRepeated20;   // 0x20
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    ProtoString_1413B9650* p48;
    unsigned char n50;
    unsigned char pad51[0x7];

    Message_14128ABD0()
        : pVtbl(g_00000001417EDB58)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        p40 = pEmpty;
        p48 = pEmpty;
        n18 = 0;
        n50 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14128ABD0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x4];
    Message_14128ABD0* pSub;   // 0x18
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x000000014128ABD0
Message_14128ABD0* sub_000000014128ABD0(Owner_14128ABD0* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_14128ABD0;
    return pThis->pSub;
}
