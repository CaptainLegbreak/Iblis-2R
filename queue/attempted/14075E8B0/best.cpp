#include "D2Assert.h"

struct Object_14075E720
{
    char pad0[0x100];
    int nCount;                 // 0x100
    int nStride;                // 0x104
    int bInitialized;           // 0x108
    int n10C;                   // 0x10C
    int n110;                   // 0x110
    int n114;                   // 0x114
    short n118;                 // 0x118
    char pad11A[0x120 - 0x11A];
    char* pData;                // 0x120
};

__forceinline unsigned short* GetSlot_14075E8B0(Object_14075E720* pThis, short nIndex)
{
    D2_ASSERT(nIndex >= 0 && nIndex < pThis->nCount);
    D2_ASSERT(pThis->bInitialized);
    return (unsigned short*)(pThis->pData + nIndex * pThis->nStride);
}

__forceinline bool IsValid_14075E8B0(Object_14075E720* pThis, int nHandle)
{
    if (nHandle == -1)
        return false;
    unsigned short* pSlot = GetSlot_14075E8B0(pThis, (short)(nHandle >> 16));
    if (*pSlot == 0)
        return false;
    return (unsigned short)nHandle == 0 || *pSlot == (unsigned short)nHandle;
}

// Frees the slot a handle names: index in the high half, serial in the low half.
// 0x000000014075E8B0
void sub_000000014075E8B0(Object_14075E720* pThis, int nHandle)
{
    D2_ASSERT(IsValid_14075E8B0(pThis, nHandle));
    int nIndex = (short)(nHandle >> 16);
    unsigned short* pSlot = GetSlot_14075E8B0(pThis, nIndex);
    *pSlot = 0;
    if (nIndex < pThis->n10C)
        pThis->n10C = nIndex;
    if (nIndex == pThis->n110)
    {
        do
        {
            pSlot = (unsigned short*)((char*)pSlot - pThis->nStride);
        } while (--pThis->n110 >= 0 && *pSlot == 0);
    }
    --pThis->n114;
}
