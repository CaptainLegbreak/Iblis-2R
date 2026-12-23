#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;
struct D2SkillListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
    char p008[0x68];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                           // 0x068
    int dwOwnerTypeEx;                         // 0x06C
};
struct D2MonsterDataStrc
{
    char p000[0x38];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    int nTargetY;                           // 0x034
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x89];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
    char p2D4[0xFC4];
    int nItemStats;                         // 0x1298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SkillsTxt
{
    char p000[0x70];
    int dwAuraFilter;                       // 0x070
    short nAuraStat;                        // 0x074
    char p076[0xA];
    int dwAuraLenCalc;                      // 0x080
    int dwAuraRangeCalc;                    // 0x084
    char p088[0x1A];
    short wAuraTargetState;                 // 0x0A2
};
struct StatList;
struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void (*pStateRemoveCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x28
};
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct AttractArg_14045B670
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    unsigned char nUnitType;                // 0x18
    int nUnitId;                            // 0x1C
    int nLength;                            // 0x20
};

D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same objects under the type names this unit uses
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId);   // 0x00000001403772D0
void sub_0000000140339DC0(D2UnitStrc* pUnit);   // 0x0000000140339DC0
void sub_0000000140339C50(D2UnitStrc* pUnit);   // 0x0000000140339C50
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x00000001403AEF40
// iblis: differs it returns the state list; other units drop the result
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
// iblis: differs the callers in this build zero-extend the second argument from one byte
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x0000000140436870
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
int sub_000000014045A390(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014045A390
int sub_000000014045AE70(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014045AE70
int sub_000000014045B570(D2UnitStrc* pUnit, AttractArg_14045B670* pArg);   // 0x000000014045B570
// iblis: differs the same objects under the type names this unit uses
void sub_000000014045B500(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x000000014045B500
// iblis: differs the same objects under the type names this unit uses
int sub_00000001403ADA40(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, int (*pfCallback)(D2UnitStrc* pUnit, AttractArg_14045B670* pArg), AttractArg_14045B670* pArg);   // 0x00000001403ADA40
// iblis: differs the same objects under the type names this unit uses

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    return GetPathTarget(pPath, pUnit);
}

inline unsigned char GetUnitType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline unsigned int GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline void SetFlagEx(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}

inline D2UnitStrc* GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && pUnit->pMonsterData->pAiControl)
    {
        D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl->pGame)
            return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
    }
    return nullptr;
}

inline void LeaveOwner(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = GetMinionOwner(pUnit);
    if (pOwner && pOwner->dwUnitType == 1)
    {
        if (pOwner == pUnit)
            sub_0000000140339DC0(pUnit);
        else
            sub_0000000140339C50(pUnit);
    }
}

// SKILLS_SrvDo059_Attract (1.14d 0x005C3B90, body from Iblis-Codex): the monsters around the target go for it.
// 0x000000014045B670
int sub_000000014045B670(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    if (!sub_000000014045A390(pGame, pUnit, pTarget))
        return 0;
    if (pSkillsTxt->nAuraStat < -1 || pSkillsTxt->nAuraStat >= GetTables(pGame->nItemsTxtVersion)->nItemStats
        || pSkillsTxt->wAuraTargetState < 0 || pSkillsTxt->wAuraTargetState >= GetTables(pGame->nItemsTxtVersion)->nStates)
        return 0;
    const unsigned char nDifficulty = sub_0000000140377340(pGame, pUnit).nFirst;
    SetFlagEx(pUnit);
    sub_0000000140379F40(pTarget, 1, 1);
    // the third argument is never read and the link removed it, so its value here is not known
    sub_0000000140436870(pGame, pTarget, nullptr, 9);
    LeaveOwner(pTarget);
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraRangeCalc, nSkill, nLevel);
    const int nBaseLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraLenCalc, nSkill, nLevel);
    const int nLength = sub_000000014045AE70(pGame->nItemsTxtVersion, nDifficulty, nBaseLength);
    AttractArg_14045B670 tArg;
    tArg.pGame = pGame;
    tArg.pUnit = pUnit;
    tArg.nSkill = nSkill;
    tArg.nSkillLevel = nLevel;
    tArg.nLength = nLength;
    tArg.nUnitType = GetUnitType(pTarget);
    tArg.nUnitId = GetUnitId(pTarget);
    sub_00000001403ADA40(pGame, pSkillsTxt->dwAuraFilter, pUnit, nRange, sub_000000014045B570, &tArg);
    D2CurseStrc tCurse;
    tCurse.nState = pSkillsTxt->wAuraTargetState;
    tCurse.pStateRemoveCallback = sub_000000014045B500;
    tCurse.nStatValue = 0;
    tCurse.pUnit = pUnit;
    tCurse.pTarget = pTarget;
    tCurse.nSkill = nSkill;
    tCurse.nSkillLevel = nLevel;
    tCurse.nDuration = nLength;
    tCurse.nStat = -1;
    ApplyState(&tCurse);
    return 1;
}
