#include "D2Assert.h"

struct Object_1407CF660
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

// 0x00000001407CF660
void sub_00000001407CF660(Object_1407CF660* pThis)
{
    D2_ASSERT(pThis->bInitialized);
    pThis->n110 = -1;
    pThis->n114 = 0;
    pThis->n10C = 0;
    pThis->n118 = (short)0x8000;
    int i = 0;
    while (i < pThis->nCount)
    {
        int nOffset = i++ * pThis->nStride;
        *(short*)(pThis->pData + nOffset) = 0;
    }
}
