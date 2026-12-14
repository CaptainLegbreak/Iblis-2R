// Makes a shared int set to 0: one block from the default allocator holds the reference counts and the value
// (std::make_shared's layout), and the pointer pair is returned.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern const char g_000000014171D658[];   // 0x000000014171D658

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCountBase_14016E820
{
    RefCountBase_14016E820() : nUses(1), nWeaks(1) {}

    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};

struct SharedBlock_14016E820 : RefCountBase_14016E820
{
    SharedBlock_14016E820()
    {
        pVtbl = g_000000014171D658;
        new (&uStorage.nValue) int();
    }

    union Storage
    {
        Storage() {}
        int nValue;
    } uStorage;                             // 0x10
};

struct SharedInt_14016E820
{
    int* pValue;                            // 0x00
    SharedBlock_14016E820* pBlock;          // 0x08
};

// 0x000000014016E820
SharedInt_14016E820 sub_000000014016E820()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    SharedBlock_14016E820* pBlock = new (pAllocator->Alloc(0x18, 0x10)) SharedBlock_14016E820();
    SharedInt_14016E820 tResult;
    tResult.pBlock = pBlock;
    tResult.pValue = &pBlock->uStorage.nValue;
    return tResult;
}
