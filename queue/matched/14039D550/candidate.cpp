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
    float fMilliseconds;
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
    char pad130[0x8D];
    unsigned char nVersion;
};
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; char pad107[0x69]; int dwGameFrame; };
struct Record_1400C5F30
{
    char pad00[0x3A];
    short nSubMissile[3];
    char pad40[6];
    short nHitSubMissile[4];
    char pad4E[0xE];
    int dwParam[5];
    int dwHitPar[3];
};
struct Record_1401B7560
{
    char pad00[0x80];
    int dwAuraLenCalc;
    int auraRange;
    char pad88[0x1A];
    short nAuraState;
    char padA4[0xEC];
    int dwCalc[4];
    char pad1A0[0x1C];
    int nParam2;
};

struct Object_1401B5340;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80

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

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline int D2_Max(int a, int b)
{
    return a < b ? b : a;
}

inline int SKILLS_EvalCalc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

int sub_000000014039CFA0(D2GameStrc* pGame, D2UnitStrc* pMissile, int nPeriod, int nRange);   // 0x000000014039CFA0
// iblis: differs the first argument is the game

// 0x000000014039D550
int MISSMODE_SrvDo27_Tornado(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return 2;

    const int nSkillId = MISSILE_GetSkill(pMissile);
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 2;

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nLevel = MISSILE_GetLevel(pMissile);
    int nPeriod = pMissilesTxtRecord->dwParam[0];
    if (nPeriod <= 0)
        nPeriod = D2_Max(SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel), 1);

    int nRange = pMissilesTxtRecord->dwParam[1];
    if (nRange <= 0)
        nRange = D2_Max(SKILLS_EvalCalc(pGame, pOwner, pSkillsTxtRecord->auraRange, nSkillId, nLevel), 1);

    return sub_000000014039CFA0(pGame, pMissile, nPeriod, nRange);
}
