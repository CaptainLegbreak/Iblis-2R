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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct String_1411487C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_1411487C0()
    {
        nCapacity = 0x800000000000000full;
        nSize = 0;
        pData = aBuffer;
        pData[0] = 0;
    }
};

struct Counts_1411487C0
{
    int nUses;                      // 0x08
    int nWeaks;                     // 0x0C

    virtual void Slot0();
    Counts_1411487C0() : nUses(1), nWeaks(1) {}
};
struct Block_1411487C0 : Counts_1411487C0
{
    String_1411487C0 tValue;        // 0x10

    void Slot0() override;          // 0x00000001400784A0
    Block_1411487C0() {}
};

struct SharedString_1411487C0
{
    String_1411487C0* pValue;   // 0x00
    Block_1411487C0* pBlock;    // 0x08
};

// Makes a shared empty string.
// 0x00000001411487C0
SharedString_1411487C0* sub_00000001411487C0(SharedString_1411487C0* pResult)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block_1411487C0), 0x10);
    Block_1411487C0* p = pMemory ? new (pMemory) Block_1411487C0() : nullptr;
    pResult->pValue = &p->tValue;
    pResult->pBlock = p;
    return pResult;
}
