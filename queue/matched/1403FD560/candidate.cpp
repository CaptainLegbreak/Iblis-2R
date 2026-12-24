#include "D2Assert.h"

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
};

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0

inline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0xFFFFFFFF;
    return pUnit->dwClassId;
}

inline int MISSILE_GetSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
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

inline int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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

struct Game;
struct Unit_1402CAF80;
Unit_1402CAF80* sub_00000001403AF9F0(Game* pGame, Unit_1402CAF80* pOwner, int nSkillId, int nSkillLevel, int nCastId, int nMissileId, int nX, int nY);   // 0x00000001403AF9F0

inline void MISSILE_CopyTargetX(D2UnitStrc* pSource, D2UnitStrc* pDestination)
{
    int* pSourceX = MISSILE_GetTargetXPointer(pSource);
    int* pDestinationX = MISSILE_GetTargetXPointer(pDestination);
    if (pSourceX && pDestinationX)
        *pDestinationX = *pSourceX;
}

inline int MISSILE_GetHitSubMissile(const short& nMissile)
{
    return nMissile;
}

inline D2UnitStrc* MISSMODE_CreateHitSubMissile(D2GameStrc* pGame, D2UnitStrc* pOwner, const int& nSkillId, const int& nSkillLevel, const int& nCastId, const int& nMissileId, const int& nX, const int& nY)
{
    return reinterpret_cast<D2UnitStrc*>(sub_00000001403AF9F0(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit_1402CAF80*>(pOwner), nSkillId, nSkillLevel, nCastId, nMissileId, nX, nY));
}

// 0x00000001403FD560
int MISSMODE_SrvHit36_MissileInAir(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 1;
    const short nSubMissile = pMissilesTxtRecord->nHitSubMissile[0];
    if (nSubMissile < 0)
        return 1;

    if (pUnit)
        return 0;

    D2UnitStrc* pSubMissile = MISSMODE_CreateHitSubMissile(pGame, SUNIT_GetOwner(pGame, pMissile), MISSILE_GetSkill(pMissile), MISSILE_GetLevel(pMissile), UNITS_GetCastId(pMissile), nSubMissile, CLIENTS_GetUnitX(pMissile), CLIENTS_GetUnitY(pMissile));
    if (pSubMissile)
        MISSILE_CopyTargetX(pMissile, pSubMissile);
    return 1;
}
