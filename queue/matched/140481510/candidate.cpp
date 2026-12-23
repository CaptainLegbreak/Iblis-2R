#include "D2Assert.h"
#include <string.h>

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x40];
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[0x4];
    int nSkillId;                          // 0x50
    int nPreviousType;                      // 0x54
    char unk0x58[0x48];
    int bCollisionValid;                    // 0xA0
    int nPreviousSpeed;                     // 0xA4
    char unk0xA8[0x1C];
    int nDirOffset;                         // 0xC4
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct MissileParams
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char unk0x48[0x14];
    int nFrames;                            // 0x5C
    char unk0x60[0x8];
    int nCastId;                            // 0x68
    char unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    int nField78 = 0;                       // 0x78
    char unk0x7C[0x10];
    bool bField8C = false;                  // 0x8C
    int nField90 = 0;                       // 0x90
};
struct Record_1401B7560;
struct StatRecord;
struct StatList;
struct Unit;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
void STATLIST_SetUnitStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
void sub_000000014026B2A0(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140295640(Unit* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140295640
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790
int sub_00000001404495E0(D2UnitStrc* pUnit, int nSkillId);   // 0x00000001404495E0

__forceinline int STATLIST_UnitGetBaseStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pUnit->stats), nStat << 16 | nLayer, pRecord);
}

// The body of 0x000000014026CD40, with the flags its table holds for the type.
inline void PATH_SetType(D2DynamicPathStrc* pPath, int nType, unsigned int nFlags)
{
    if ((nFlags & 0x2000) && !(pPath->dwFlags & 0x4000))
        pPath->nPreviousType = pPath->nSkillId;
    if ((nFlags & 0x8000) && !(pPath->dwFlags & 0x10000))
        pPath->nPreviousSpeed = pPath->bCollisionValid;
    pPath->dwFlags &= 0xFFF800FF;
    pPath->dwFlags |= nFlags;
    pPath->nSkillId = nType;
    pPath->nDirOffset = 0;
    D2_ASSERT(pPath->nPreviousType != 11);
    D2_ASSERT(pPath->nPreviousType != 8);
}

inline D2DynamicPathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= dwFlag;
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// Launches the skill's missile at the unit's target with path type 14, and raises its damage by the skill's percentage.
// 0x0000000140481510
int sub_0000000140481510(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (!sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId))
        return 0;
    const int nMissile = sub_00000001404495E0(pUnit, nSkillId);
    if (nMissile <= 0)
        return 0;
    int nX;
    int nY;
    if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
        return 0;
    UNITS_SetFlagEx(pUnit, 0x40);
    MissileParams tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 0x20;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pUnit;
    tParams.nTargetX = nX;
    tParams.nTargetY = nY;
    tParams.nSkill = nSkillId;
    tParams.nSkillLevel = nSkillLevel;
    tParams.nMissile = nMissile;
    D2UnitStrc* pMissile = Create(pGame, reinterpret_cast<D2MissileStrc*>(&tParams));
    if (!pMissile)
        return 0;
    D2DynamicPathStrc* pPath = UNITS_GetPath(pMissile);
    PATH_SetType(pPath, 14, 0x60000);
    sub_000000014026B2A0(pPath, pMissile, 0, 1);
    const int nPercent = sub_0000000140295640(reinterpret_cast<Unit*>(pUnit), nSkillId, nSkillLevel);
    if (nPercent)
    {
        int nDamage = STATLIST_UnitGetBaseStat(pMissile, 52, 0);
        nDamage = DATATBLS_ApplyRatio(nDamage, nPercent + 100, 100);
        STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pMissile), 52, nDamage, 0);
        nDamage = STATLIST_UnitGetBaseStat(pMissile, 53, 0);
        nDamage = DATATBLS_ApplyRatio(nDamage, nPercent + 100, 100);
        STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pMissile), 53, nDamage, 0);
    }
    return 1;
}
