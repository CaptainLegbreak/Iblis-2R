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
    char pad20[8];
    int nHomeType, nHomeGUID;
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

extern "C" float __cdecl ceilf(float _X);   // 0x00000001415A72F8

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
}

struct D2UnitGUIDStrc { int dwUnitType, dwClassId, dwUnitId; };
struct D2MissileInitStrc
{
    D2GameStrc* pGame;
    D2UnitStrc* pSource;
    D2UnitStrc* pTarget;
    D2UnitStrc* pOwner;
    int nDamage;
};
extern const void* const g_00000001417337E8[];   // 0x00000001417337E8
struct D2MissileInitCallback
{
    const void* pTable;
    D2GameStrc* pGame;
    unsigned long long aStorage[3];
};
struct Entry_140254A60;
struct Unit_140254A60;
struct D2StateListStrc { char pad00[0x20]; int nState; char pad24[0x44]; D2StateListStrc* pNext; };
struct D2StatListExStrc { char pad00[0x1C]; int dwFlags; char pad20[0xB0]; D2StateListStrc* pFirst; D2StateListStrc* pSecond; };
extern const void* const g_00000001417337E8[];   // 0x00000001417337E8
void sub_00000001402DD4B0(D2StateListStrc* pStatList, D2UnitStrc* pUnit);   // 0x00000001402DD4B0
bool sub_0000000140296960(D2UnitStrc* pOwner, D2UnitStrc* pMissile, int nDamage, int nStartFrame, int nEndFrame, D2MissileInitCallback* pCallback);   // 0x0000000140296960

inline int MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwFlags;
}

inline void MISSILE_SetFlags(D2UnitStrc* pUnit, int nFlags)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (pData)
        pData->dwFlags = nFlags;
}

inline void MISSILE_SetHomeUnit(D2UnitStrc* pUnit, D2UnitStrc* pHome)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    if (pHome)
    {
        pData->nHomeType = pHome->dwUnitType;
        pData->nHomeGUID = pHome->dwUnitId;
    }
    else
    {
        pData->nHomeType = 0;
        pData->nHomeGUID = -1;
    }
}

inline D2StateListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListExStrc* pStatListEx = reinterpret_cast<D2StatListExStrc*>(pUnit->pStatList);
    if (pStatListEx && pStatListEx->dwFlags < 0 && nState)
    {
        for (D2StateListStrc* pList = pStatListEx->pFirst; pList; pList = pList->pNext)
        {
            if (pList->nState == nState)
                return pList;
        }
        for (D2StateListStrc* pList = pStatListEx->pSecond; pList; pList = pList->pNext)
        {
            if (pList->nState == nState)
                return pList;
        }
    }
    return nullptr;
}

inline void MISSILE_ClearFlags(D2UnitStrc* pUnit, int nFlags)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (pData)
        pData->dwFlags &= ~nFlags;
}

// 0x00000001404035E0
void sub_00000001404035E0(D2MissileInitStrc* pInit, D2UnitStrc* pMissile)
{
    MISSILE_SetHomeUnit(pMissile, pInit->pTarget);

    if (MISSILE_GetFlags(pInit->pSource) & 8 && pInit->pOwner)
    {
        D2StateListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pInit->pOwner, 216);
        if (pStatList)
        {
            sub_00000001402DD4B0(pStatList, pMissile);
            MISSILE_SetFlags(pInit->pSource, MISSILE_GetFlags(pInit->pSource) & ~8);
        }
    }

    if (pInit->nDamage > 0)
    {
        const int nCurrentFrame = MISSILE_GetCurrentFrame(pMissile);
        const int nGameFrame = pInit->pGame->dwGameFrame;
        const int nEndFrame = nGameFrame + nCurrentFrame;
        D2MissileInitCallback tCallback;
        tCallback.pTable = g_00000001417337E8;
        tCallback.pGame = pInit->pGame;
        sub_0000000140296960(pInit->pOwner, pMissile, pInit->nDamage, nGameFrame, nEndFrame, &tCallback);
    }
}
