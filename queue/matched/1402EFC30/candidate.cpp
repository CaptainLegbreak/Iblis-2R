#include "D2Assert.h"

struct Entry3_14172F8F0 { int nA; int nB; int nC; };
struct Entry2_14172FAF0 { int nA; int nB; };
extern const Entry3_14172F8F0 g_000000014172F8F0[];   // 0x000000014172F8F0
extern const Entry2_14172FAF0 g_000000014172FAF0[];   // 0x000000014172FAF0

struct Node_1402EFC30 { char pad00[8]; int nType; /*0x08*/ char pad0C[0x14]; Node_1402EFC30* pNext; /*0x20*/ };
struct Out_1402EFC30 { int nIndex; int nSub; /*0x04*/ char pad08[8]; unsigned long long nFlags; /*0x10*/ };
struct Info_1402EFC30 { char pad000[0x830]; unsigned char nSlot; /*0x830*/ };
struct Owner_1402EFC30 {
    char pad000[0x18]; int* pStates; /*0x18*/ char pad020[0x1A8];
    Info_1402EFC30* pInfo; /*0x1C8*/ char pad1D0[0x10]; int nKind; /*0x1E0*/ char pad1E4[0x14]; int nVariant; /*0x1F8*/
};
struct Self_1402EFC30 {
    Node_1402EFC30* pFirst; char pad08[0x38]; Out_1402EFC30* pOut; /*0x40*/ char pad48[0x48]; Owner_1402EFC30* pOwner; /*0x90*/
};

// 0x00000001402EFC30
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf)
{
    int nIndex = 0;
    int nSub = -1;
    for (Node_1402EFC30* pNode = pSelf->pFirst; pNode; pNode = pNode->pNext)
    {
        switch (pNode->nType)
        {
        case 0: nIndex |= 1; break;
        case 1: nIndex |= 8; break;
        case 2: nIndex |= 2; break;
        case 3: nIndex |= 4; break;
        }
    }

    Owner_1402EFC30* pOwner = pSelf->pOwner;
    switch (pSelf->pOwner->nKind)
    {
    case 3: nIndex += 0x34; break;
    case 4: nIndex += 0x6C; break;
    case 7: nIndex += 0xA7; break;
    case 8: nIndex += 0xCD; break;
    case 10: nIndex += 0x101; break;
    case 13: nIndex += 0x12D; break;
    case 14: nIndex = g_000000014172F8F0[nIndex].nA; break;
    case 15:
        nIndex = g_000000014172F8F0[nIndex].nB;
        if (pOwner->nVariant == 0x34 && nIndex == 0x169)
            nSub = 2;
        else if (pOwner->nVariant == 0x36 && (nIndex == 0x167 || nIndex == 0x169))
            nSub = 3;
        break;
    case 17: nIndex += 0x19D; break;
    case 18: nIndex += 0x1E1; break;
    case 19: nIndex += 0x1FD; break;
    case 22: nIndex += 0x2F1; break;
    case 23:
        nIndex = g_000000014172F8F0[nIndex].nC;
        if (pOwner->nVariant == 0x54)
        {
            if (nIndex == 0x296)
                nIndex = 0x298;
        }
        else if (pOwner->nVariant == 0x55 && nIndex == 0x295)
        {
            nIndex = 0x297;
        }
        break;
    case 24: nIndex += 0x298; break;
    case 25: nIndex += 0x2C0; break;
    case 28: nIndex += 0x344; break;
    case 33:
    {
        Owner_1402EFC30* pUnit = pSelf->pOwner;
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->pStates);
        nIndex = (pUnit->pStates[pUnit->pInfo->nSlot + 1] == 1) ? nIndex : nIndex + 0x3EA;
    }
        break;
    case 32: nIndex = g_000000014172FAF0[nIndex].nA; break;
    case 34: nIndex += 0x422; break;
    case 35: nIndex = g_000000014172FAF0[nIndex].nB; break;
    default:
        D2_ASSERT(false);
    }

    if (nIndex)
    {
        Out_1402EFC30* pOut = pSelf->pOut;
        pOut->nFlags &= ~2ull;
        pOut->nIndex = nIndex;
        pOut->nSub = nSub;
    }
    return pSelf;
}
