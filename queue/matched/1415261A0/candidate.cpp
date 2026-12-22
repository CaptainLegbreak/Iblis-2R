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

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_141360490
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141360490()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

extern const char g_00000001418216C8[];   // 0x00000001418216C8

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_1415261A0
{
    const void* pVtbl;                         // 0x00
    LiteString_141360490 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    int n38;
    int n3C;
    int n40;
    int n44;
    Message_1415261A0()
        : pVtbl(g_00000001418216C8)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1415261A0
{
    unsigned char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    unsigned char pad34[0x78 - 0x34];
    Message_1415261A0* pSub;   // 0x80
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001415261A0
Message_1415261A0* sub_00000001415261A0(Owner_1415261A0* pThis)
{
    pThis->nHasBits |= 0x400;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1415261A0;
    return pThis->pSub;
}
