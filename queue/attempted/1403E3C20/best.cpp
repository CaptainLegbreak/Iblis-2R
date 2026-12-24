// A monster's attack or skill mode on its frame: a used skill runs (twice on the frame or sequence point when its path
// work finished); without one, a mode that fires a missile creates it at the difficulty's monster skill level (the
// monster's own level for a mercenary), and a mode without a missile hits its target and wears its items.
#include "D2Assert.h"

struct D2SkillStrc
{
    char p000[0x14];
    int dwFlags;                            // 0x14
};
struct D2SkillListStrc
{
    char p000[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char p000[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x65];
    int nSkillUseCounter;                   // 0x16C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int dwAnimMode;                         // 0x00C
    char p010[0x28];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0x2A];
    unsigned char nActionFrame;             // 0x06A
    char p06B[0x1D];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int dwFlags;                   // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2MissileUnit_1403E3C20
{
    char p000[0x1B4];
    unsigned char nFlag1B4;                 // 0x1B4
};
struct D2DifficultyLevelsTxt
{
    char p00[0x0C];
    int dwMonsterSkillBonus;                // 0x0C
    char p10[0x84 - 0x10];
};
struct D2DataTablesStrc
{
    char p000[0x1518];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct StatRecord;

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_0000000140378850(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378850
void sub_00000001403B2C20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403B2C20
void sub_00000001403E47F0(D2UnitStrc* pUnit, unsigned int nHigh);   // 0x00000001403E47F0
void sub_000000014027F7E0(D2UnitStrc* pUnit, float fRate);   // 0x000000014027F7E0
int sub_00000001403E1A30(D2UnitStrc* pUnit, int nIndex);   // 0x00000001403E1A30
int sub_0000000140297DB0(D2UnitStrc* pUnit, int bRecurring);   // 0x0000000140297DB0
D2MissileUnit_1403E3C20* sub_00000001403AF750(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pOwner, int a4, int nSkillLevel, int nCounter, int a7, int a8, int a9, int a10, int a11);   // 0x00000001403AF750
void sub_00000001403E1AD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissileId);   // 0x00000001403E1AD0
void MONSTERMODE_AllocateTargetCombat(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x000000014042E440
void sub_000000014039B150(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int Min(int a, int b);
inline int Max(int a, int b);
inline D2DifficultyLevelsTxt* GetDifficultyLevelsTxtRecord(unsigned char nVersion, unsigned int nDifficulty)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    int n = nDifficulty > 0 ? nDifficulty : 0;
    const int nMax = pTables->nDifficultyLevelsTxtRecordCount - 1;
    return &pTables->pDifficultyLevelsTxt[n < nMax ? n : nMax];
}

inline int Min(int a, int b) { return a < b ? a : b; }
inline int Max(int a, int b) { return a > b ? a : b; }

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

inline bool IsAtActionPoint(D2UnitStrc* pUnit)
{
    if (pUnit->dwAnimMode == 14)
        return (pUnit->dwFlagEx & 0x40) != 0;
    return pUnit->nActionFrame == 1;
}

inline unsigned int NextSkillUseCounter(D2GameStrc* pGame)
{
    if (!pGame)
        return -1;
    int nCounter = pGame->nSkillUseCounter + 1;
    if (pGame->nSkillUseCounter == 0x7FFFFFFE)
        nCounter = 1;
    pGame->nSkillUseCounter = nCounter;
    return nCounter;
}

inline D2UnitStrc* GetTargetUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// 0x00000001403E3C20
int sub_00000001403E3C20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, unsigned int nHigh)
{
    D2_ASSERT(pUnit);

    D2SkillStrc* pSkill = pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr;
    if (pSkill)
    {
        const int nFlags = pSkill->dwFlags;
        if (nFlags & 1)
        {
            sub_0000000140378760(pGame, pUnit);
            if (sub_0000000140378850(pGame, pUnit) == 2)
            {
                pSkill->dwFlags = nFlags | 2;
                sub_00000001403B2C20(pGame, pUnit);
                if (pUnit->dwAnimMode == 14)
                {
                    if (!(pUnit->dwFlagEx & 0x40))
                        goto NoSecond;
                }
                else if (pUnit->nActionFrame != 1)
                {
                    goto NoSecond;
                }
            }
        }
        sub_00000001403E47F0(pUnit, nHigh);
        sub_00000001403B2C20(pGame, pUnit);
        sub_000000014027F7E0(pUnit, 1.0f);
        goto Done;
    NoSecond:
        sub_00000001403E47F0(pUnit, nHigh);
        sub_000000014027F7E0(pUnit, 1.0f);
        goto Done;
    }

    {
    const int bRecurring = sub_00000001403E1A30(pUnit, pUnit->dwAnimMode);
    if (bRecurring)
    {
        sub_0000000140378850(pGame, pUnit);
        sub_000000014027F7E0(pUnit, 1.0f);
        if (pUnit->dwFlags & 0x8000000)
            return 2;
        if (pUnit->dwAnimMode == 14)
        {
            if (!(pUnit->dwFlagEx & 0x40))
                goto Done;
        }
        else if (pUnit->nActionFrame != 1)
        {
            goto Done;
        }
    }

    const int nSavedCounter = pUnit->dwOwnerGUID;
    pUnit->dwOwnerGUID = NextSkillUseCounter(pGame);
    const int nMissileId = sub_0000000140297DB0(pUnit, bRecurring);
    if (nMissileId >= 0)
    {
        const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
        int nSkillLevel = GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, tStyle.nFirst)->dwMonsterSkillBonus + 1;
        if (pUnit->dwFlagEx & 0x200)
            nSkillLevel = GetStat(pUnit, 12, 0);
        D2MissileUnit_1403E3C20* pMissile = sub_00000001403AF750(pGame, nMissileId, pUnit, 0, nSkillLevel, pUnit->dwOwnerGUID, 0, 0, 0, 0, 1);
        if (pMissile)
        {
            if (!(nMissileId - 0xEE <= 1u || nMissileId == 0x196))
                pMissile->nFlag1B4 = 1;
            sub_00000001403E1AD0(pGame, pUnit, nMissileId);
        }
    }
    else
    {
        sub_00000001403E47F0(pUnit, nHigh);
        MONSTERMODE_AllocateTargetCombat(pUnit, pGame);
        sub_0000000140378760(pGame, pUnit);
        D2UnitStrc* pTarget = GetTargetUnit(pUnit);
        if (pTarget)
            sub_000000014039B150(pGame, pUnit, pTarget, 0, true);
    }
    pUnit->dwOwnerGUID = nSavedCounter;
    }
Done:
    return 1;
}
