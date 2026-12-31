#include "D2Assert.h"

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
struct D2StaticPathStrc_14039D6C0
{
    char pad00[0x10];
    int nX, nY;
};
struct D2MissileDataStrc_14039D6C0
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
struct D2SeedStrc
{
    unsigned int nLowSeed, nHighSeed;
};
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned dwUnitId;
    int mode;
    D2MissileDataStrc_14039D6C0* pMissileData;
    char pad18[0x10];
    D2SeedStrc pSeed;
    char pad30[8];
    union {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc_14039D6C0* pStaticPath;
    };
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
struct Record_1401B7560
{
    char pad00[0x70];
    int dwAuraFilter;
    char pad74[0xC];
    int dwAuraLenCalc;
    int auraRange;
    char pad88[0x1A];
    short nAuraState;
    char padA4[0xEC];
    int dwCalc[4];
    char pad1A0[0x18];
    int dwParam[8];
};
struct D2MissileStrc
{
    unsigned dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX, nY;
    int nTargetX, nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill, nSkillLevel;
    int nLoops;
    char pad48[0x20];
    int castId;
    char pad6C[0x2C];
};

struct Object_1401B5340;
extern "C" float __cdecl ceilf(float _X);                                   // 0x0000000141518C38
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill); // 0x0000000140067390
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);    // 0x00000001400C5F30
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId,
                         int nSkillLevel);                                 // 0x000000014028D240
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID); // 0x000000014032BC80
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile);         // 0x0000000140399200
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);             // 0x00000001403AEEA0

inline int UNITS_GetUnitType(const D2UnitStrc* const& pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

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
    D2MissileDataStrc_14039D6C0* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkill;
}

inline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc_14039D6C0* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

inline int* MISSILE_GetTargetXPointer(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 3)
        return nullptr;
    D2MissileDataStrc_14039D6C0* pData = pUnit->pMissileData;
    if (!pData)
        return nullptr;
    return &pData->nTargetX;
}

inline int MISSILE_GetTargetX(D2UnitStrc* pUnit)
{

    if (!(MISSILE_GetTargetXPointer(pUnit)))
        return 0;
    return *(MISSILE_GetTargetXPointer(pUnit));
}

inline void MISSILE_SetTargetX(D2UnitStrc* pUnit, int nTargetX)
{
    int* pTargetX = MISSILE_GetTargetXPointer(pUnit);
    if (pTargetX)
        *pTargetX = nTargetX;
}

inline int MISSILE_GetRemainingFrames(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3 || !pUnit->pMissileData)
        return 0;
    return pUnit->pMissileData->nTotalFrames - static_cast<int>(ceilf(pUnit->pMissileData->flCurrentFrame / 40.0f));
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
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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

inline int SKILLS_EvalCalc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline void SEED_InitLowSeed(D2SeedStrc* pSeed, int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nNew = pSeed->nLowSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&nNew + 4);
    pSeed->nLowSeed = *(unsigned int*)&nNew;
    return pSeed->nLowSeed;
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, const int& nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return (unsigned int)SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return (unsigned int)SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x000000014039D6C0
int MISSMODE_SrvDo28_Volcano(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->nSubMissile[0] < 0)
        return 2;

    const int& nSkillId = MISSILE_GetSkill(pMissile);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 2;

    const int& nLevel = MISSILE_GetLevel(pMissile);
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
        return sub_0000000140399200(pGame, pMissile);

    int nAuraRange = pMissilesTxtRecord->dwParam[1];
    if (nAuraRange <= 0)
        nAuraRange = D2_Max(SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->auraRange, nSkillId, nLevel), 1);

    int nFrames = pMissilesTxtRecord->dwParam[0];
    if (nFrames <= 0)
        nFrames = D2_Max(SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel), 1);

    const int& nRemainingFrames = MISSILE_GetRemainingFrames(pMissile);
    if (nRemainingFrames > pMissilesTxtRecord->dwParam[2] && nRemainingFrames < pMissilesTxtRecord->dwParam[3] &&
        !(nRemainingFrames % nFrames))
    {
        D2SeedStrc* pSeed = &pMissile->pSeed;
        SEED_InitLowSeed(pSeed, MISSILE_GetTargetX(pMissile));
        const unsigned int& nOffsetX = SEED_RollLimitedRandomNumber(pSeed, 2 * nAuraRange + 1) - nAuraRange;
        const int& nOffsetY = SEED_RollLimitedRandomNumber(pSeed, 2 * nAuraRange + 1) - nAuraRange;
        MISSILE_SetTargetX(pMissile, pMissile->pSeed.nLowSeed);

        D2MissileStrc missileParams = {};
        missileParams.dwFlags = 0x520;
        missileParams.pOwner = pOwner;
        missileParams.pOrigin = pMissile;
        missileParams.nTargetX = CLIENTS_GetUnitX(pMissile) + nOffsetX;
        missileParams.nTargetY = CLIENTS_GetUnitY(pMissile) + nOffsetY;
        missileParams.nSkill = nSkillId;
        missileParams.nGfxArg = pMissilesTxtRecord->dwParam[4];
        missileParams.castId = UNITS_GetCastId(pMissile);
        missileParams.nSkillLevel = nLevel;
        missileParams.nMissile = pMissilesTxtRecord->nSubMissile[0];
        Create(pGame, &missileParams);
    }

    return sub_0000000140399200(pGame, pMissile);
}
