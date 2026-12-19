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

extern const char g_0000000141751600[];   // 0x0000000141751600
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownFieldSet_1407135F0
{
    void* pFields;
    UnknownFieldSet_1407135F0() : pFields(nullptr) {}
};

// A generated protobuf (2.x) message, 0x38 bytes.
struct Message_1407135F0
{
    const void* pVtbl;                         // 0x00
    UnknownFieldSet_1407135F0 tUnknownFields;  // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    int n18;                                   // 0x18
    int n1C;                                   // 0x1C
    ProtoString_1413B9650* p20;                // 0x20
    void* p28;                                 // 0x28
    int n30;                                   // 0x30
    Message_1407135F0()
        : pVtbl(g_0000000141751600)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        sub_0000000140713320();
        p20 = g_0000000141DEAF58;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        p28 = 0;
        n30 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1407135F0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;   // 0x10
    unsigned char pad14[0x1C];
    Message_1407135F0* pSub;   // 0x30
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001407135F0
Message_1407135F0* sub_00000001407135F0(Owner_1407135F0* pThis)
{
    pThis->nHasBits |= 0x8;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1407135F0();
    return pThis->pSub;
}
