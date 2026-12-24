#include <cstring>
#include <intrin.h>


struct Allocator_00000001409C4090
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Entry_00000001409C4090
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

extern volatile long g_0000000141C1DD88; // 0x0000000141C1DD88

// Allocates a zeroed entry and gives it the next id.
// 0x00000001409C4090
Entry_00000001409C4090* sub_00000001409C4090(Allocator_00000001409C4090* pAllocator)
{
    Entry_00000001409C4090* pEntry = (Entry_00000001409C4090*)pAllocator->Alloc(0x68, 8);
    memset(pEntry, 0, sizeof(Entry_00000001409C4090));
    pEntry->nId = _InterlockedIncrement(&g_0000000141C1DD88);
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
