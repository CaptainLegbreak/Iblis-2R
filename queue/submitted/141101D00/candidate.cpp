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

struct LiteString_141101D00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_141101D00()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

struct Array_141101D00
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    Array_141101D00() : pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr) {}
};

struct Record_141101D00
{
    void* p00;                          // 0x00
    LiteString_141101D00 tFirst;        // 0x08
    LiteString_141101D00 tSecond;       // 0x30
    Array_141101D00 tItems;             // 0x58

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_141101D00
{
    Record_141101D00* p;

    explicit Owner_141101D00(Record_141101D00* pRecord) : p(pRecord) {}
    ~Owner_141101D00();
};

// Makes a new empty record on the default allocator.
// 0x0000000141101D00
Owner_141101D00 sub_0000000141101D00()
{
    return Owner_141101D00(new Record_141101D00());
}
