extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct sub_00000001407EA300_Shared;
struct sub_00000001407EA300_VTable
{
    void* pfnSlot0;
    void (*pfnDestroy)(sub_00000001407EA300_Shared* pThis);
};
struct sub_00000001407EA300_Shared
{
    sub_00000001407EA300_VTable* pVTable;
    long volatile nRefs;
};

// 0x00000001407EA300
void sub_00000001407EA300(sub_00000001407EA300_Shared** ppShared)
{
    sub_00000001407EA300_Shared* pShared = *ppShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->pVTable->pfnDestroy(pShared);
}
