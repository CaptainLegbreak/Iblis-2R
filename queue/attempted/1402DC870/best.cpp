#include "D2Assert.h"

struct Sub_1402DC870
{
    char gap00[0x10];
    short nWord;                // 0x10
    char gap12[2];
    float fValue;               // 0x14
};

struct Path_1402DC870
{
    char gap00[0x10];
    unsigned short nWord;       // 0x10
    char gap12[0x36];
    unsigned int nFlags;        // 0x48
    char gap4C[4];
    unsigned int nType;         // 0x50
    int nPrevious;              // 0x54
    char gap58[0x64];
    unsigned char nDistance;    // 0xBC
    unsigned char nFieldBD;     // 0xBD
    char gapBE[6];
    int nDirection;             // 0xC4
};

struct Unit_1402DC870
{
    int nType;                  // 0x00
    char gap04[0xC];
    Sub_1402DC870* pSub;        // 0x10
    char gap18[0x10];
    int nField28;               // 0x28
    int nField2C;               // 0x2C
    char gap30[8];
    Path_1402DC870* pPath;      // 0x38
};

void sub_000000014026B2A0(Path_1402DC870* pPath, Unit_1402DC870* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0

// 0x00000001402DC870
void sub_00000001402DC870(Unit_1402DC870* pUnit, int nArg)
{
    if (!pUnit)
        return;
    int nValue = 0;
    if (pUnit->nType == 3)
    {
        if (pUnit->pSub)
            nValue = pUnit->pSub->nWord;
        if (nValue >= 0x4E)
        {
            pUnit->pSub->nWord = 0x4D;
            nValue = 0x4D;
            if (pUnit->nType == 3 && pUnit->pSub)
                pUnit->pSub->fValue = 3080.0f;
        }
    }
    D2_ASSERT(pUnit->nType != 5);

    Path_1402DC870* pPath = pUnit->pPath;
    unsigned short nPathWord = pPath->nWord;
    pUnit->nField2C = 0x29A;
    pUnit->nField28 = nPathWord + nArg;
    pPath->nFlags = (pPath->nFlags & 0xFFFE00FFu) | 0x60000u;
    int nPrevious = pPath->nPrevious;
    pPath->nType = 10;
    pPath->nDirection = 0;
    D2_ASSERT(nPrevious != 11);
    D2_ASSERT(nPrevious != 8);
    unsigned char nDistance = (unsigned char)nValue;
    if (nDistance >= 0x4D)
        nDistance = 0x4D;
    pPath->nFieldBD = nDistance;
    pPath->nDistance = nDistance;
    sub_000000014026B2A0(pPath, pUnit, 0, 1);
}
