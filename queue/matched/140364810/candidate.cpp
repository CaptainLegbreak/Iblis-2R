#include "D2Assert.h"

struct D2DynamicPathStrc { unsigned short wOffsetX; unsigned short wPosX; unsigned short wOffsetY; unsigned short wPosY; };
struct D2StaticPathStrc { char pad00[0x10]; int nXPos; int nYPos; };

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[4];
    unsigned int id;                        // 0x08
    char pad0C[0x2C];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };   // 0x38
    char pad40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char pad0000[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

struct D2PlayerPetNodeStrc
{
    unsigned int nFlags;                    // 0x00
    int nPetId;                             // 0x04
    char petInfo[16];                       // 0x08
    D2PlayerPetNodeStrc* pNext;             // 0x18
};

static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
void sub_00000001403632B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetId, int nValue);     // 0x00000001403632B0

__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline D2UnitStrc* FindMonster(D2GameStrc* pGame, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(1, pGame, nUnitId);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitId)
                return pUnit;
        }
    }
    return nullptr;
}

inline int GetDistanceSquared(int nX1, int nY1, int nX2, int nY2)
{
    int nX = nX2 - nX1;
    int nY = nY2 - nY1;
    return nX * nX + nY * nY;
}

// Releases each pet of the player that has wandered more than 40 tiles away.
// 0x0000000140364810
void sub_0000000140364810(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2PlayerPetNodeStrc** ppPets)
{
    D2PlayerPetNodeStrc* pNext;
    for (D2PlayerPetNodeStrc* pPet = *ppPets; pPet; pPet = pNext)
    {
        pNext = pPet->pNext;
        if (pPet->nFlags & 1)
            continue;
        D2UnitStrc* pMonster = FindMonster(pGame, pPet->nPetId);
        if (pMonster && GetDistanceSquared(GetX(pPlayer), GetY(pPlayer), GetX(pMonster), GetY(pMonster)) > 0x640)
            sub_00000001403632B0(pGame, pPlayer, pPet->nPetId, 1);
    }
}
