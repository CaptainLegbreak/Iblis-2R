struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
// A repeated field: elements, current size, allocated size, total size.
struct RepeatedField_141377A20
{
    void** ppElements;
    int nCurrentSize;
    int nAllocatedSize;
    int nTotalSize;

    RepeatedField_141377A20() : ppElements(nullptr), nCurrentSize(0), nAllocatedSize(0), nTotalSize(0) {}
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

extern const char g_000000014171E280[];   // 0x000000014171E280

// A generated protobuf (2.x) message, 0x78 bytes.
struct Message_141377A20
{
    const void* pVtbl;                         // 0x00
    LiteString_1412D59C0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* p38;
    RepeatedField_141377A20 tFirst;
    RepeatedField_141377A20 tSecond;
    bool b70;
    int n74;
    Message_141377A20()
        : pVtbl(g_000000014171E280)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        p38 = nullptr;
        b70 = false;
        n74 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141377A20
{
    unsigned char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    unsigned char pad34[0x40 - 0x34];
    Message_141377A20* pSub;   // 0x40
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141377A20
Message_141377A20* sub_0000000141377A20(Owner_141377A20* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141377A20;
    return pThis->pSub;
}
