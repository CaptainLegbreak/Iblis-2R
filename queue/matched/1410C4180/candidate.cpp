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

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct String_1410C4180
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1410C4180()
    {
        nCapacity = 0x800000000000000full;
        nSize = 0;
        pData = aBuffer;
        pData[0] = 0;
    }
};

struct Counts_1410C4180
{
    int nUses;                      // 0x08
    int nWeaks;                     // 0x0C

    virtual void Slot0();
    Counts_1410C4180() : nUses(1), nWeaks(1) {}
};
struct Block_1410C4180 : Counts_1410C4180
{
    String_1410C4180 tValue;        // 0x10

    void Slot0() override;          // 0x00000001400784A0
    Block_1410C4180() {}
};

struct SharedString_1410C4180
{
    String_1410C4180* pValue;   // 0x00
    Block_1410C4180* pBlock;    // 0x08
};

// Makes a shared empty string.
// 0x00000001410C4180
SharedString_1410C4180* sub_00000001410C4180(SharedString_1410C4180* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_1410C4180), 0x10);
    Block_1410C4180* p = pMemory ? new (pMemory) Block_1410C4180() : nullptr;
    pResult->pValue = &p->tValue;
    pResult->pBlock = p;
    return pResult;
}
