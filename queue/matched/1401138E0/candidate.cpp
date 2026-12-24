#include "D2Assert.h"

// sub_0046D310_AiType7 (1.14d 0x0046D310 in Source/D2Client/ENGINE/Gfx.cpp, body from Iblis-Codex), D2R form: a
// client-side unit in mode 1 standing on blocked ground acts at once; else, with another live unit near it, it
// steps away from it when closer than 6, wanders off at random three times in ten, or waits 5.

struct D2UnitStrc;
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char p08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char p44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};
struct D2MonsterDataStrc
{
    char p00[0x48];
    int nAiTimer;                           // 0x48
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char p008[4];
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    unsigned int nLowSeed;                  // 0x028
    unsigned int nHighSeed;                 // 0x02C
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x120];
    D2UnitStrc* pRoomNext;                  // 0x160
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void* sub_0000000140112950(D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc** ppBest, int* pnBest);   // 0x0000000140112950
// iblis: differs the caller tests the whole return register
void sub_0000000140225D80(D2DynamicPathStrc* pPath, int nMask);   // 0x0000000140225D80
unsigned short sub_0000000140263330(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x0000000140263330
void sub_0000000140112F10(D2UnitStrc* pUnit);   // 0x0000000140112F10
int GFX_StepAwayFromUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140112BC0
void sub_0000000140112DA0(D2UnitStrc* pUnit, unsigned char nScale, int nEvent, int nArg);   // 0x0000000140112DA0

inline int AI_GetUnitMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline unsigned short COLLISION_CheckMask(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    return sub_0000000140263330(pRoom, nX, nY, nMask);
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline D2UnitStrc* UNITS_GetRoomNext(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}

inline void GFXUTIL_ForEachUnitInAdjacentRooms(D2UnitStrc* pUnit, D2UnitStrc** ppFound, int* pnDistance)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        D2ActiveRoomStrc* pAdjacent = ppRooms[i];
        D2_ASSERT(pAdjacent);
        for (D2UnitStrc* pTarget = pAdjacent->pUnitFirst; pTarget; pTarget = UNITS_GetRoomNext(pTarget))
        {
            if (sub_0000000140112950(pUnit, pTarget, ppFound, pnDistance))
                return;
        }
    }
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline unsigned long long SEED_Roll(D2UnitStrc* pUnit)
{
    unsigned long long lSeed = pUnit->nHighSeed + 0x6AC690C5ull * pUnit->nLowSeed;
    pUnit->nLowSeed = static_cast<unsigned int>(lSeed);
    pUnit->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

inline int* AI_GetTimer(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    int* pTimer = &pMonsterData->nAiTimer;
    if (!pMonsterData)
        pTimer = nullptr;
    return pTimer;
}

// 0x00000001401138E0
void sub_00000001401138E0(D2UnitStrc* pUnit, D2UnitStrc* pFound, int nDistance)
{
    if (AI_GetUnitMode(pUnit) != 1)
        return;

    if (COLLISION_CheckMask(UNITS_GetRoom(pUnit), UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0x1C0))
    {
        sub_0000000140112F10(pUnit);
        return;
    }

    pFound = nullptr;
    nDistance = 0x7FFFFFFF;
    GFXUTIL_ForEachUnitInAdjacentRooms(pUnit, &pFound, &nDistance);
    if (!pFound)
        return;

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    sub_0000000140225D80(pPath, 0x3C01);
    if (nDistance < 6)
    {
        sub_0000000140225D80(pPath, 0xC01);
        if (!GFX_StepAwayFromUnit(pUnit, pFound, 6, 1, 0x78))
            sub_0000000140112DA0(pUnit, 6, 1, 0x78);
        return;
    }

    if ((int)((unsigned int)SEED_Roll(pUnit) % 100) < 30)
    {
        sub_0000000140112DA0(pUnit, 2, 1, 0);
        return;
    }

    if (int* pTimer = AI_GetTimer(pUnit))
        *pTimer = 5;
}
