// 0x0000000140501920  D2Game\src\Player\PlayerPets.cpp
// D2R-only (player pets). Removes the pets of one type (live ones, flag 0 clear) that are farther from the player
// than a range. The position reads are CmnAccess.h's inline accessors (asserts at lines 1706 and 1738).
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2GameStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;
    int nPetId;
    unsigned char pad0008[0x10];
    D2PlayerPetNodeStrc* pNext;
};

struct D2PlayerPetEntryStrc
{
    D2PlayerPetNodeStrc* pPets;
};

int sub_00000001403412C0(int nX1, int nY1, int nX2, int nY2); // 0x00000001403412C0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId); // 0x000000014048FE80
void sub_00000001404FFD30(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue); // 0x00000001404FFD30

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x0000000140501920
void sub_0000000140501920_RemoveFarPets(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetEntryStrc* pEntry, int nRange)
{
    D2PlayerPetNodeStrc* pNext;
    for (D2PlayerPetNodeStrc* pNode = pEntry->pPets; pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        if (pNode->nFlags & 1)
            continue;

        D2UnitStrc* pPet = SUNIT_GetServerUnit(pGame, 1, pNode->nPetId);
        if (!pPet)
            continue;

        if (sub_00000001403412C0(UNITS_GetXPosition(pPlayer), UNITS_GetYPosition(pPlayer), UNITS_GetXPosition(pPet), UNITS_GetYPosition(pPet)) > nRange)
            sub_00000001404FFD30(pGame, pPlayer, pNode->nPetId, 1);
    }
}
