// Draws a unit: its place on the screen, with the perspective view's scale, then its shadow, its light and the unit itself.
// The helpers defined inline have no call here: the link inlined them. Their 1.14d bodies are in Iblis-Codex (UNITS_GetClientCoordX and Y, 0x006B9910).
#include "D2Assert.h"

struct D2MonsterDataStrc
{
    char pad00[0x1A];
    unsigned char nTypeFlag;                // 0x1A
};
struct D2StaticPathStrc
{
    char pad00[8];
    int nScreenX;                           // 0x08
    int nScreenY;                           // 0x0C
};
struct D2DynamicPathStrc
{
    char pad00[8];
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char pad018[0x38 - 0x18];
    union                                   // 0x038
    {
        D2StaticPathStrc* pStaticPath;
        D2DynamicPathStrc* pDynamicPath;
    };
    void* p40;                              // 0x040
    char pad048[0x58 - 0x48];
    int n58;                                // 0x058
    char pad05C[0x124 - 0x5C];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagsEx;                 // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char nVersion;                 // 0x1BD
};
struct D2ObjectsTxt
{
    char pad00[0xF1];
    unsigned char aOrderFlag[8];            // 0xF1
};
struct Record_1400DD730
{
    char pad00[0xC8];
    short nXOffset;                         // 0xC8
    short nYOffset;                         // 0xCA
    short nZOffset;                         // 0xCC
};

extern int g_0000000141A88E00;   // 0x0000000141A88E00
extern int g_0000000141A88E04;   // 0x0000000141A88E04
extern int g_0000000141EEE5D0;   // 0x0000000141EEE5D0
extern int g_0000000141EDE58C;   // 0x0000000141EDE58C
extern int g_0000000141EEE5D4;   // 0x0000000141EEE5D4
extern int g_0000000141EEE5E0[0x2000];   // 0x0000000141EEE5E0
extern int g_0000000141D706C4;   // 0x0000000141D706C4
extern int g_0000000141D706B4;   // 0x0000000141D706B4
int sub_00000001401456D0(D2UnitStrc* pUnit, int bForce);   // 0x00000001401456D0
int sub_000000014027E370(D2UnitStrc* pUnit);   // 0x000000014027E370
// iblis: differs the same object, seen through the types this unit names
int sub_000000014027E3F0(D2UnitStrc* pUnit);   // 0x000000014027E3F0
D2ObjectsTxt* sub_000000014029C050(unsigned char nVersion, unsigned int nClassId);   // 0x000000014029C050
// iblis: differs the same object, seen through the types this unit names
int sub_000000014008FA70();   // 0x000000014008FA70
int sub_000000014008FDB0();   // 0x000000014008FDB0
int sub_00000001400E1E00(D2UnitStrc* pUnit, int nArg, int nX, int nY, int bFlag, int bFlat);   // 0x00000001400E1E00
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nClassId);   // 0x00000001400DD730
void sub_00000001401CBB50(D2UnitStrc* pUnit, int nArg);   // 0x00000001401CBB50
void sub_00000001401CBC30(D2UnitStrc* pUnit, int nArg);   // 0x00000001401CBC30

inline int D2GFX_GetPerspective()
{
    return g_0000000141A88E04 ? g_0000000141A88E00 : 0;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    int nType = 6;
    if (pUnit)
        nType = pUnit->dwUnitType;
    return nType;
}
inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if ((unsigned int)pUnit->dwUnitType <= 1 && pUnit->p40)
        return pUnit->n58;
    return pUnit->mode;
}
inline void UNITS_SetFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->dwFlags |= nFlag;
}
inline int UNITS_IsFlatObject(D2UnitStrc* pUnit)
{
    int bFlat = 0;
    if (pUnit && pUnit->dwUnitType == 2)
    {
        D2ObjectsTxt* pTxt = sub_000000014029C050(pUnit->nVersion, pUnit->dwClassId);
        if (pTxt->aOrderFlag[(unsigned int)UNITS_GetAnimMode(pUnit)] == 2)
            bFlat = 1;
    }
    return bFlat;
}
inline int PATH_GetClientCoordX(D2DynamicPathStrc* pPath)
{
    return pPath->nTargetX;
}
inline int UNITS_GetClientCoordX(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nScreenX;
    default:
        return PATH_GetClientCoordX(pUnit->pDynamicPath);
    }
}
inline int PATH_GetClientCoordY(D2DynamicPathStrc* pPath)
{
    return pPath->nTargetY;
}
inline int UNITS_GetClientCoordY(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nScreenY;
    default:
        return PATH_GetClientCoordY(pUnit->pDynamicPath);
    }
}
// Iblis-Codex 0x006B9910 (D3D_PerspectiveTransformScale).
inline void D3D_PerspectiveTransformScale(int nX, int nY, int nUnused, int* pScreenX, int* pScreenY, int bAlternate)
{
    int nA = ((nX - g_0000000141EEE5D0) * 24) >> 16;
    int nB = ((nY - g_0000000141EDE58C) * 24) >> 16;
    int nSum = (nB + nA) * 724;
    int nDepth = (nSum * -512) >> 10;
    int nAngle = (nSum * 886) >> 20;
    int nCos = g_0000000141EEE5E0[(nAngle - 0x1000) & 0x1FFF];

    int nHeight = (nDepth * nCos) >> 20;
    *pScreenX = (((nB - nA) * nCos * 724) >> 20) + g_0000000141D706C4 / 2;
    *pScreenY = g_0000000141D706B4 / 2 + nHeight - 16;

    int nValue = nHeight - (((nDepth + 0x37400) * g_0000000141EEE5E0[(nAngle - 0xF80) & 0x1FFF]) >> 20);
    if (bAlternate)
        g_0000000141EEE5D4 = (nValue * 0x4CC) >> 10;
    else
        g_0000000141EEE5D4 = (nValue * 0x466) >> 10;
}

// 0x0000000140145A10
void sub_0000000140145A10(D2UnitStrc* pUnit, int nArg, int bForce)
{
    if (!sub_00000001401456D0(pUnit, bForce))
        return;
    const int nPerspective = D2GFX_GetPerspective();
    int nX = sub_000000014027E370(pUnit);
    int nY = sub_000000014027E3F0(pUnit);
    const int nType = UNITS_GetUnitType(pUnit);
    int bFlag = 0;
    if (nPerspective)
    {
        D3D_PerspectiveTransformScale(nX, nY, 0, &nX, &nY, UNITS_IsFlatObject(pUnit));
        nX += sub_000000014008FA70();
        nY += sub_000000014008FDB0();
    }
    else
    {
        nX = UNITS_GetClientCoordX(pUnit);
        nY = UNITS_GetClientCoordY(pUnit);
    }

    switch (nType)
    {
    default:
        if (sub_00000001400E1E00(pUnit, nArg, nX, nY, 0, 1))
            UNITS_SetFlag(pUnit, 0x10000000);
        break;
    case 3:
    {
        Record_1400DD730* pRecord = sub_00000001400DD730(!pUnit ? (unsigned char)0 : pUnit->nVersion, !pUnit ? 0xFFFFFFFF : pUnit->dwClassId);
        if (pRecord)
        {
            if (sub_00000001400E1E00(pUnit, nArg, nX + pRecord->nXOffset, nY + pRecord->nZOffset + pRecord->nYOffset, 0, 1))
                UNITS_SetFlag(pUnit, 0x10000000);
        }
        break;
    }
    case 0:
        sub_00000001401CBB50(pUnit, nArg);
        if (sub_00000001400E1E00(pUnit, nArg, nX, nY, 0, 1))
            UNITS_SetFlag(pUnit, 0x10000000);
        sub_00000001401CBC30(pUnit, nArg);
        break;
    case 1:
        if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
            bFlag = pUnit->pMonsterData->nTypeFlag >> 6 & 1;
        sub_00000001401CBB50(pUnit, nArg);
        if (sub_00000001400E1E00(pUnit, nArg, nX, nY, bFlag, 1))
            UNITS_SetFlag(pUnit, 0x10000000);
        sub_00000001401CBC30(pUnit, nArg);
        break;
    }
    if (nPerspective)
        g_0000000141EEE5D4 = 0x100;
}
