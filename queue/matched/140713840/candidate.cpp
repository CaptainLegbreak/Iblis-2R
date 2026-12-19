#include "D2R/Allocator.h"
extern const char g_0000000141750B40[];   // 0x0000000141750B40
struct Data_140713840
{
    const void* pVtbl;
    void* p08;
    int n10;
    int n14;
    int n18;
    int n1C;
    int n20;
    int n24;
    short n28;
    char n2A;
    static void* operator new(decltype(sizeof 0) nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    Data_140713840()
    {
        pVtbl = g_0000000141750B40;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        n28 = 0;
        n2A = 0;
        n10 = 0;
    }
};
struct Owner_140713840
{
    char _unk0x00[0x10];
    int flags;                  // +0x10
    char _unk0x14[0x3C];
    Data_140713840* pData;      // +0x50
};

// Sets flag 0x80 and returns the owner's data block, creating it on first use.
// 0x0000000140713840
Data_140713840* sub_0000000140713840(Owner_140713840* pOwner)
{
    pOwner->flags |= 0x80;
    if (!pOwner->pData)
        pOwner->pData = new Data_140713840;
    return pOwner->pData;
}
