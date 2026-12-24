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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern void* g_0000000141631598[];   // 0x0000000141631598

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct RefCountBase_1401405C0
{
    RefCountBase_1401405C0() : nUses(1), nWeaks(1) {}

    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};

struct SharedBlock_1401405C0 : RefCountBase_1401405C0
{
    SharedBlock_1401405C0()
    {
        pVtbl = g_0000000141631598;
        memset(&uStorage, 0, sizeof(uStorage));
    }

    union Storage
    {
        Storage() {}
        int nValue;
    } uStorage;                             // 0x10
};

struct SharedInt_1401405C0
{
    int* pValue;                            // 0x00
    SharedBlock_1401405C0* pBlock;          // 0x08
};

// 0x00000001401405C0
SharedInt_1401405C0 sub_00000001401405C0()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    SharedBlock_1401405C0* pBlock = new (pAllocator->Alloc(0x18, 0x10)) SharedBlock_1401405C0();
    SharedInt_1401405C0 tResult;
    tResult.pValue = &pBlock->uStorage.nValue;
    tResult.pBlock = pBlock;
    return tResult;
}
