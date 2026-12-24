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

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_1412D59C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412D59C0()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

extern const char g_0000000141719420[];   // 0x0000000141719420

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_141336B00
{
    const void* pVtbl;                         // 0x00
    LiteString_1412D59C0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    int n38;
    int n3C;
    void* p40;
    Message_141336B00()
        : pVtbl(g_0000000141719420)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        n38 = 0;
        n3C = 0;
        p40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141336B00
{
    unsigned char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    unsigned char pad34[0x70 - 0x34];
    Message_141336B00* pSub;   // 0x70
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141336B00
Message_141336B00* sub_0000000141336B00(Owner_141336B00* pThis)
{
    pThis->nHasBits |= 0x20;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141336B00;
    return pThis->pSub;
}
