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

struct LiteString_14107D940
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14107D940()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

struct Array_14107D940
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    Array_14107D940() : pBegin(nullptr), pEnd(nullptr), pCapacity(nullptr) {}
};

struct Record_14107D940
{
    void* p00;                          // 0x00
    LiteString_14107D940 tFirst;        // 0x08
    LiteString_14107D940 tSecond;       // 0x30
    Array_14107D940 tItems;             // 0x58

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_14107D940
{
    Record_14107D940* p;

    explicit Owner_14107D940(Record_14107D940* pRecord) : p(pRecord) {}
    ~Owner_14107D940();
};

// Makes a new empty record on the default allocator.
// 0x000000014107D940
Owner_14107D940 sub_000000014107D940()
{
    return Owner_14107D940(new Record_14107D940());
}
