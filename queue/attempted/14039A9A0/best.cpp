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
struct Record_1400C5F30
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

extern "C" float __cdecl ceilf(float _X);   // 0x0000000141518C38
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140399200

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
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
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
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

__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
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

struct D2LevelRecordStrc { char pad00[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char pad00[0x90]; D2LevelRecordStrc* pLevel; };
struct D2ActiveRoomStrc { char pad00[0x18]; D2DrlgRoomStrc* pDrlgRoom; };

void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001402818C0
struct Path;
struct Unit;
void sub_0000000140224420(Path* pPath, Unit* pUnit, int nArg3, int nArg4);   // 0x0000000140224420

inline D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2UnitStrc* pTarget = PATH_GetTargetUnit(UNITS_GetDynamicPath(pUnit));
    if (pTarget == pUnit)
        return nullptr;
    return pTarget;
}

inline void PATH_SetTargetPos(D2DynamicPathStrc* pPath, const int& nX, const int& nY)
{
    if (!pPath)
        return;
    pPath->nAimY = nY;
    pPath->nAimX = nX;
    pPath->pTargetUnit = nullptr;
}

inline int D2signum(int nValue)
{
    if (nValue > 0)
        return 1;
    if (nValue < 0)
        return -1;
    return 0;
}

inline int MISSMODE_Step(int nFrom, int nTo, int nStep)
{
    if (nTo > nFrom)
        return nStep;
    if (nTo < nFrom)
        return -nStep;
    return 0;
}

inline void MISSMODE_Offset(D2UnitStrc* pMissile, D2UnitStrc* pTarget, int nStep, int* pX, int* pY)
{
    const int nMissileX = CLIENTS_GetUnitX(pMissile);
    const int nMissileY = CLIENTS_GetUnitY(pMissile);
    const int nTargetX = CLIENTS_GetUnitX(pTarget);
    const int nTargetY = CLIENTS_GetUnitY(pTarget);
    *pX = MISSMODE_Step(nMissileX, nTargetX, nStep);
    *pY = MISSMODE_Step(nMissileY, nTargetY, nStep);
}

// 0x000000014039A9A0
int MISSMODE_SrvDo11_FingerMageSpider(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 2;

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pMissile);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pTarget && pOwner)
        pTarget = SUNIT_GetTargetUnit(pGame, pOwner);

    if (pTarget)
    {
        int nFrames = pMissilesTxtRecord->dwParam[0];
        if (nFrames <= 0)
            nFrames = 5;

        if (!(MISSILE_GetCurrentFrame(pMissile) % nFrames) && UNITS_GetDistanceToOtherUnit(pMissile, pTarget) <= pMissilesTxtRecord->dwParam[1])
        {
            const int nMissileX = CLIENTS_GetUnitX(pMissile);
            const int nMissileY = CLIENTS_GetUnitY(pMissile);
            const int nTargetX = CLIENTS_GetUnitX(pTarget);
            const int nTargetY = CLIENTS_GetUnitY(pTarget);
            const int nParam = D2_Max(pMissilesTxtRecord->dwParam[2], 1);
            int nX = 0;
            int nY = 0;
            if (nTargetX > nMissileX)
                nX = nParam;
            else if (nTargetX < nMissileX)
                nX = -nParam;
            if (nTargetY > nMissileY)
                nY = nParam;
            else if (nTargetY < nMissileY)
                nY = -nParam;
            PATH_SetTargetPos(UNITS_GetDynamicPath(pMissile), nX + CLIENTS_GetUnitX(pMissile), nY + CLIENTS_GetUnitY(pMissile));
            sub_0000000140224420(reinterpret_cast<Path*>(UNITS_GetDynamicPath(pMissile)), reinterpret_cast<Unit*>(pMissile), 0, 1);
        }
    }

    return sub_0000000140399200(pGame, pMissile);
}
