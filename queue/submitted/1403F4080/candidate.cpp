// iblis: std:c++17
#include "D2Assert.h"

#include <math.h>

struct StatList;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc
{
    unsigned short wOffsetX, wX, wOffsetY, wY;
    char pad08[8];
    unsigned short wTargetX, wTargetY;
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
    char pad18[0x18];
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
};

extern "C" float __cdecl ceilf(float _X);   // 0x00000001415A72F8
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
int sub_00000001403F17D0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F17D0

inline unsigned int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}


inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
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

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x00000001402C1B20
void CreateCollision(D2GameStrc* pGame, D2UnitStrc* pMissile, int nArg3, int nArg4, int nMissileId, int nArg6);   // 0x00000001403F2790
void sub_00000001403F3F50(D2GameStrc* pGame, D2UnitStrc* pMissile, int nLevelId);   // 0x00000001403F3F50

inline int MISSILE_GetRange(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel)
{
    return MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, nCalc, nMissileId, nLevel);
}

inline int MISSILE_GetRange(D2GameStrc* pGame, D2UnitStrc* pMissile, unsigned int nCalc, int nMissileId, int nLevel)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    return MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, nCalc, nMissileId, nLevel);
}

inline unsigned char MISSILE_GetTriggered(D2UnitStrc* pUnit)
{
    unsigned char* pTriggered = reinterpret_cast<unsigned char*>(MISSILE_GetTargetXPointer(pUnit));
    if (!pTriggered)
        return 0;
    return *pTriggered;
}

// 0x00000001403F4080
int MISSMODE_SrvDo17_CairnStones(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 2;

    const int nCurrentFrame = MISSILE_GetCurrentFrame(pMissile);
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nClassId = MISSILE_GetClassId(pMissile);
    const int nCalc = pMissilesTxtRecord->dwRangeCalc;
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, pOwner, nCalc, nClassId, nLevel);
    if (pMissilesTxtRecord->nSubMissile[0] > 0 && nCurrentFrame < nRange - pMissilesTxtRecord->dwParam[0] && nCurrentFrame > pMissilesTxtRecord->dwParam[0])
        CreateCollision(pGame, pMissile, pMissilesTxtRecord->dwParam[2], pMissilesTxtRecord->dwParam[1], pMissilesTxtRecord->nSubMissile[0], 5);

    if (pMissilesTxtRecord->dwParam[3] >= 0 && !MISSILE_GetTriggered(pMissile) && nCurrentFrame <= pMissilesTxtRecord->dwParam[0] + pMissilesTxtRecord->dwParam[4])
        sub_00000001403F3F50(pGame, pMissile, pMissilesTxtRecord->dwParam[3]);

    return sub_00000001403F17D0(pGame, pMissile);
}
