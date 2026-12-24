#include <intrin.h>

struct sub_00000001407791E0_Shared;
struct sub_00000001407791E0_VTable
{
    void* pfnSlot0;
    void (*pfnDestroy)(sub_00000001407791E0_Shared* pThis);
};
struct sub_00000001407791E0_Shared
{
    sub_00000001407791E0_VTable* pVTable;
    long volatile nRefs;
};

// 0x00000001407791E0
void sub_00000001407791E0(sub_00000001407791E0_Shared** ppShared)
{
    sub_00000001407791E0_Shared* pShared = *ppShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->pVTable->pfnDestroy(pShared);
}
