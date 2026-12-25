#include <string.h>
struct sub_0000000140C6D100_Link
{
    unsigned short nClass;                  // 0x00
    unsigned short n02;                     // 0x02
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int nLife;                              // 0x1C
    int nState;                             // 0x20
    int n24;                                // 0x24
    void* p28;                              // 0x28
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
struct IAllocator_415AEB00;
struct AllocatorVtbl_1400F5830
{
    void* pDestroy;                         // 0x00
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long);   // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1400F5830* pVTable;       // 0x00
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// The file's own list head: nothing outside takes its address, so the new entry can't alias it.
static sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
sub_0000000140C6D100_Link* sub_00000001400F5790(unsigned int dwUnitId);   // 0x00000001400F5790
void sub_00000001400F57C0(unsigned int dwUnitId);   // 0x00000001400F57C0

// Adds a pet to the roster or updates its entry: its owner, type and class.
// 0x00000001400F5830
void sub_00000001400F5830(unsigned int dwUnitId, unsigned int dwOwnerId, int nType, unsigned short nClass)
{
    if (nType == 7)
        sub_00000001400F57C0(dwUnitId);
    sub_0000000140C6D100_Link* pLink = sub_00000001400F5790(dwUnitId);
    if (pLink)
    {
        pLink->dwOwnerId = dwOwnerId;
        pLink->nType = nType;
        pLink->nClass = nClass;
        pLink->nState = 0;
        return;
    }
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    auto pfAlloc = pAllocator->pVTable->pfAlloc;
    pLink = (sub_0000000140C6D100_Link*)pfAlloc(pAllocator, sizeof(*pLink), 16);
    memset(pLink, 0, sizeof(*pLink));
    pLink->dwUnitId = dwUnitId;
    pLink->dwOwnerId = dwOwnerId;
    pLink->nType = nType;
    pLink->nClass = nClass;
    pLink->nLife = 100;
    pLink->pNext = g_0000000141DEAAD0;
    g_0000000141DEAAD0 = pLink;
}
