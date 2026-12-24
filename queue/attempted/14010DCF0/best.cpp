// Where a unit's sound comes from, as an offset from the player.
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct Coords_14010DCF0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2CoordStrc() {}
    D2CoordStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2DynamicPathStrc
{
    char pad00[8];
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2StaticPathStrc
{
    char pad00[8];
    D2CoordStrc tCoords;                    // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x38 - 4];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EF669C;   // 0x0000000141EF669C
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_000000014010DAD0(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014010DAD0

inline D2CoordStrc UNITS_GetClientCoords(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoords;
    default:
        return D2CoordStrc(pUnit->pDynamicPath->nX, pUnit->pDynamicPath->nY);
    }
}

inline void SOUND_GetUnitCoords(D2UnitStrc* pUnit, int nFlags, int* pX, int* pY)
{
    D2_ASSERT(pUnit);
    D2CoordStrc tCoords = UNITS_GetClientCoords(pUnit);
    if (pUnit->dwUnitType == 3 && (nFlags & 3))
        sub_000000014010DAD0(pUnit, &tCoords);
    *pY = tCoords.nY;
    *pX = tCoords.nX;
}

inline void LINE_Intersect(int nX1, int nY1, float fSlope1, int nX2, int nY2, float fSlope2, int* pX, int* pY)
{
    const float fX1 = (float)nX1;
    const float fY1 = (float)nY1;
    const float fA = fX1 * fSlope1;
    const float fX = (fY1 + fA - nX2 * fSlope2 - nY2) / (fSlope1 - fSlope2);
    *pX = (int)fX;
    *pY = (int)(fA - fX * fSlope1 + fY1);
}

// 0x000000014010DCF0
void sub_000000014010DCF0(D2UnitStrc* pUnit, int nSound, int nFlags, Coords_14010DCF0* pOffset)
{
    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
    {
        Coords_14010DCF0 tNone = {};
        *pOffset = tNone;
        return;
    }

    int nPlayerX;
    int nPlayerY;
    SOUND_GetUnitCoords(pPlayer, 0, &nPlayerX, &nPlayerY);
    int nUnitX;
    int nUnitY;
    SOUND_GetUnitCoords(pUnit, nFlags, &nUnitX, &nUnitY);
    if (!g_0000000141EF669C && nSound == 0xA27)
    {
        LINE_Intersect(nPlayerX, nPlayerY, -2.0f, nUnitX, nUnitY, 0.5f, &nUnitX, &nUnitY);
    }

    pOffset->fX = (float)(nUnitX - nPlayerX);
    pOffset->fY = (float)(nUnitY - nPlayerY);
    pOffset->fZ = 0.0f;
}
