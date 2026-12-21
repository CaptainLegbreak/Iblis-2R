#include "D2Assert.h"

struct Data_1403AEDB0
{
    int nType;                      // 0x00
    char aPad04[8];
    int nMode;                      // 0x0C
    char aPad10[0x114];
    unsigned int nFlags124;         // 0x124
    unsigned int nFlags128;         // 0x128
};

void sub_00000001403C9CA0(void* pUnused, Data_1403AEDB0* pData, int nType, int nId);   // 0x00000001403C9CA0
int sub_000000014029D850(Data_1403AEDB0* pData, int nId);   // 0x000000014029D850
int sub_000000014029D1C0(Data_1403AEDB0* pData, int nId, int nType);   // 0x000000014029D1C0

// 0x00000001403AEDB0
int sub_00000001403AEDB0(void* pGame, Data_1403AEDB0* pData, int nId)
{
    D2_ASSERT(pData);
    sub_00000001403C9CA0(pGame, pData, 1, nId);
    if ((pData->nFlags124 & 0x10000) != 0)
        goto handle;
    switch (pData->nType)
    {
    case 0:
        if (pData->nMode == 0 || pData->nMode == 0x11)
            goto handle;
        break;
    case 1:
        if (pData->nMode == 0 || pData->nMode == 0xC)
            goto handle;
        break;
    default:
        if ((pData->nFlags128 & 0x4000000) != 0)
            goto handle;
        break;
    }
    return sub_000000014029D1C0(pData, nId, 0);

handle:
    {
        int nResult = sub_000000014029D850(pData, nId);
        if (nResult != 0)
            return nResult;
        return sub_000000014029D1C0(pData, nId, 0);
    }
}
