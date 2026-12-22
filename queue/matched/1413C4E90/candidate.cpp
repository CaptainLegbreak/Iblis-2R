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

extern const char g_00000001418064A0[];   // 0x00000001418064A0

// A generated protobuf (2.x) message, 0x58 bytes.
struct Message_1413C4E90
{
    const void* pVtbl;                         // 0x00
    LiteString_141360490 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* p38;
    void* p40;
    void* p48;
    void* p50;
    Message_1413C4E90()
        : pVtbl(g_00000001418064A0)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1413C4E90
{
    unsigned char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    unsigned char pad34[0x58 - 0x34];
    Message_1413C4E90* pSub;   // 0x58
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001413C4E90
Message_1413C4E90* sub_00000001413C4E90(Owner_1413C4E90* pThis)
{
    pThis->nHasBits |= 0x20;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1413C4E90;
    return pThis->pSub;
}
