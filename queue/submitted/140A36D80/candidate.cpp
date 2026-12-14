extern "C" long _InterlockedIncrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedIncrement)
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Allocator_0000000140A36D80
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Entry_0000000140A36D80
{
    int nId;                    // 0x00
    char pad4[4];
    void* p08;                  // 0x08
    void* p10;                  // 0x10
    int n18;                    // 0x18
    bool b1C;                   // 0x1C
    char pad1D[3];
    int n20;                    // 0x20
    char pad24[4];
    void* p28;                  // 0x28
    void* p30;                  // 0x30
    void* p38;                  // 0x38
    void* p40;                  // 0x40
    void* p48;                  // 0x48
    void* p50;                  // 0x50
    void* p58;                  // 0x58
    void* p60;                  // 0x60
};

extern volatile long g_0000000141D0B0CC; // 0x0000000141D0B0CC

// Allocates a zeroed entry and gives it the next id.
// 0x0000000140A36D80
Entry_0000000140A36D80* sub_0000000140A36D80(Allocator_0000000140A36D80* pAllocator)
{
    Entry_0000000140A36D80* pEntry = (Entry_0000000140A36D80*)pAllocator->Alloc(0x68, 8);
    memset(pEntry, 0, sizeof(Entry_0000000140A36D80));
    pEntry->nId = _InterlockedIncrement(&g_0000000141D0B0CC);
    pEntry->p08 = nullptr;
    memset(&pEntry->p10, 0, sizeof pEntry->p10);
    memset(&pEntry->n18, 0, sizeof pEntry->n18);
    pEntry->n20 = 0;
    pEntry->p28 = nullptr;
    pEntry->p30 = nullptr;
    pEntry->p38 = nullptr;
    pEntry->p40 = nullptr;
    pEntry->p50 = nullptr;
    pEntry->p58 = nullptr;
    memset(&pEntry->b1C, 0, sizeof pEntry->b1C);
    memset(&pEntry->p48, 0, sizeof pEntry->p48);
    pEntry->p60 = nullptr;
    return pEntry;
}
