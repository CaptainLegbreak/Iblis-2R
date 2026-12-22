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
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern void* g_000000014171D658[];   // 0x000000014171D658

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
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
        memset(&uStorage, 0, sizeof(uStorage));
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
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    SharedBlock_14016E820* pBlock = new (pAllocator->Alloc(0x18, 0x10)) SharedBlock_14016E820();
    SharedInt_14016E820 tResult;
    tResult.pValue = &pBlock->uStorage.nValue;
    tResult.pBlock = pBlock;
    return tResult;
}
