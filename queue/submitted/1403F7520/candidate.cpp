// iblis: std:c++17
#include "D2Assert.h"

#include <math.h>

struct StatList;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX, wX, wOffsetY, wY;
    char pad08[8];
    unsigned short nAimX, nAimY;
    char pad14[0xC];
    D2ActiveRoomStrc* pRoom;
    char pad28[0x20];
    unsigned dwFlags;
    char pad4C[0xC];
    int nMissilePattern;
    char pad5C[0x14];
    struct D2UnitStrc* pTargetUnit;
};
struct D2StaticPathStrc { char pad00[0x10]; int nX, nY; };
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkill, nSkillLevel;
    short nTotalFrames;
    char pad12[2];
    float flCurrentFrame;
    char pad18[4];
    unsigned int dwFlags;
    char pad20[0x10];
    int nTargetX, nTargetY;
};
struct D2SeedStrc { unsigned int nLowSeed, nHighSeed; };
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;
    char pad18[0x10];
    D2SeedStrc pSeed;
    char pad30[8];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };
    char pad40[0x48];
    StatList* pStatList;
    char pad90[0x58];
    int nOwnerType, nOwnerId;
    char padF0[0x34];
    unsigned dwFlagEx;
    unsigned secondaryFlags;
    int dwOwnerGUID;
    char pad130[0x28];
    D2UnitStrc* pListNext;
    char pad160[0x5D];
    unsigned char nVersion;
};
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char nVersion;
    char pad107[0x69];
    int dwGameFrame;
    char pad174[0x20BC];
    D2UnitStrc* pPlayerList[128];
    D2UnitStrc* pMonsterList[128];
    D2UnitStrc* pObjectList[128];
    D2UnitStrc* pItemList[128];
    D2UnitStrc* pMissileList[128];
};
struct Record_1400DD730
{
    char pad00[0x3A];
    short nSubMissile[3];
    char pad40[6];
    short nHitSubMissile[4];
    char pad4E[0xE];
    int dwParam[5];
    int dwHitPar[13];
    int dwSrvCalc;
    char padA8[0x14];
    int dwRangeCalc;
    char padC0[0xE8];
    unsigned char nSubLoops;
};

extern "C" float __cdecl ceilf(float _X);   // 0x00000001415A72F8
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_00000001403F17D0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F17D0

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline int* MISSILE_GetTargetXPointer(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetX;
}

inline int* MISSILE_GetTargetYPointer(D2UnitStrc* pUnit)
{
    // non-original: an empty loop that leaves no code; it keeps the missile data's register apart from that of the X reader's copy.
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (!pUnit || pUnit->dwUnitType != 3)
        return nullptr;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetY;
}

inline int MISSILE_GetTargetX(D2UnitStrc* pUnit)
{
    int* pTargetX = MISSILE_GetTargetXPointer(pUnit);
    if (!pTargetX)
        return 0;
    return *pTargetX;
}

inline int MISSILE_GetTargetY(D2UnitStrc* pUnit)
{
    int* pTargetY = MISSILE_GetTargetYPointer(pUnit);
    if (!pTargetY)
        return 0;
    return *pTargetY;
}

inline void MISSILE_SetTargetX(D2UnitStrc* pUnit, unsigned int nTargetX)
{
    int* pTargetX = MISSILE_GetTargetXPointer(pUnit);
    if (pTargetX)
        *pTargetX = nTargetX;
}

inline void MISSILE_SetTargetY(D2UnitStrc* pUnit, unsigned int nTargetY)
{
    int* pTargetY = MISSILE_GetTargetYPointer(pUnit);
    if (pTargetY)
        *pTargetY = nTargetY;
}

inline int MISSILE_GetRemainingFrames(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nTotalFrames - (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wX;
        return 0;
    }
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wY;
        return 0;
    }
}

inline int D2_Max(int a, int b)
{
    return a < b ? b : a;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline void SEED_InitLowSeed(D2SeedStrc* pSeed, int nLowSeed)
{
    unsigned int* pLow = &pSeed->nLowSeed;
    unsigned int* pHigh = &pSeed->nHighSeed;
    *pLow = nLowSeed;
    *pHigh = 666;
}


inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nValue = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)nValue;
    pSeed->nHighSeed = (unsigned int)(nValue >> 32);
    return nValue;
}

inline void PATH_SetTargetPos(D2DynamicPathStrc* pPath, unsigned short nX, unsigned short nY)
{
    if (!pPath)
        return;
    pPath->nAimY = nY;
    pPath->nAimX = nX;
    pPath->pTargetUnit = nullptr;
}

struct Path;
struct Unit;
void sub_000000014026B2A0(Path* pPath, Unit* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0

inline unsigned int ITEMS_RollRandomNumber(D2SeedStrc* pSeed)
{
    return (unsigned int)SEED_RollRandomNumber(pSeed);
}

// 0x00000001403F7520
int MISSMODE_SrvDo35_RoyalStrikeChaosIce(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 2;

    const int nPeriod = D2_Max(pMissilesTxtRecord->dwParam[0], 1);
    if (MISSILE_GetRemainingFrames(pMissile) % nPeriod)
        return sub_00000001403F17D0(pGame, pMissile);

    D2SeedStrc* pSeed = UNITS_GetSeed(pMissile);
    if (!pSeed)
        return 2;

    SEED_InitLowSeed(pSeed, MISSILE_GetTargetX(pMissile));
    const unsigned int nPackedOffset = MISSILE_GetTargetY(pMissile);
    const int nPreviousOffsetX = (short)nPackedOffset;
    const int nPreviousOffsetY = (short)(nPackedOffset >> 16);
    int nSignedOffsetX, nSignedOffsetY;
    if (ITEMS_RollRandomNumber(pSeed) & 1)
    {
        nSignedOffsetX = nPreviousOffsetX;
        nSignedOffsetY = -nPreviousOffsetY;
    }
    else
    {
        nSignedOffsetX = -nPreviousOffsetX;
        nSignedOffsetY = nPreviousOffsetY;
    }

    int nNextOffsetX = (nSignedOffsetY + 4 * nPreviousOffsetX) / 4;
    int nNextOffsetY = (nSignedOffsetX + 4 * nPreviousOffsetY) / 4;
    if (!nNextOffsetX)
        nNextOffsetX = 1;
    if (!nNextOffsetY)
        nNextOffsetY = 1;

    const int nTargetY = nNextOffsetY + CLIENTS_GetUnitY(pMissile);
    PATH_SetTargetPos(UNITS_GetDynamicPath(pMissile), nNextOffsetX + CLIENTS_GetUnitX(pMissile), nTargetY);
    sub_000000014026B2A0(reinterpret_cast<Path*>(UNITS_GetDynamicPath(pMissile)), reinterpret_cast<Unit*>(pMissile), 0, 1);
    MISSILE_SetTargetX(pMissile, pSeed->nLowSeed);
    const unsigned short nPackedOffsetX = nNextOffsetX;
    const unsigned short nPackedOffsetY = nNextOffsetY;
    int nNextPackedOffset = nPackedOffsetX;
    nNextPackedOffset += nPackedOffsetY << 16;
    MISSILE_SetTargetY(pMissile, nNextPackedOffset);
    return sub_00000001403F17D0(pGame, pMissile);
}
