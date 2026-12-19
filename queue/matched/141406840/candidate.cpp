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
struct RepeatedField_141406840
{
    void** ppElements;
    int nCurrentSize;
    int nAllocatedSize;
    int nTotalSize;

    RepeatedField_141406840() : ppElements(nullptr), nCurrentSize(0), nAllocatedSize(0), nTotalSize(0) {}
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

extern const char g_000000014180AFF0[];   // 0x000000014180AFF0

// A generated protobuf (2.x) message, 0x78 bytes.
struct Message_141406840
{
    const void* pVtbl;                         // 0x00
    LiteString_141360490 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    void* p38;
    RepeatedField_141406840 tFirst;
    RepeatedField_141406840 tSecond;
    bool b70;
    int n74;
    Message_141406840()
        : pVtbl(g_000000014180AFF0)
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

struct Owner_141406840
{
    unsigned char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    unsigned char pad34[0x40 - 0x34];
    Message_141406840* pSub;   // 0x40
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x0000000141406840
Message_141406840* sub_0000000141406840(Owner_141406840* pThis)
{
    pThis->nHasBits |= 0x2;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_141406840;
    return pThis->pSub;
}
