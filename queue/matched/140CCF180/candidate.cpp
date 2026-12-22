#include "D2Assert.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Record_1401B7560
{
    short nId;                              // 0x000
    char unk0x002[0x210 - 0x002];
    int nPointsCalc;                        // 0x210
};
struct Skill_140CCF180
{
    Record_1401B7560* pRecord;              // 0x00
    Skill_140CCF180* pNext;                 // 0x08
    char unk0x10[0x38 - 0x10];
    int nLevel;                             // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nOwner;                             // 0x44
};
struct SkillList_140CCF180
{
    Skill_140CCF180* pFirst;
};
struct StatList_140CCF180
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char unk0x20[0xB30 - 0x20];
    unsigned int aStates[2];                // 0xB30
};
struct Unit_140CCF180
{
    int nType;                              // 0x000
    char unk0x004[0x88 - 0x04];
    StatList_140CCF180* pStats;                       // 0x088
    char unk0x090[0x100 - 0x90];
    SkillList_140CCF180* pSkills;           // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nFlagCount;                            // 0x2D0
    char unk0x2D4[0x1500 - 0x2D4];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit;
struct StatList;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int BaseStat(StatList*, int, StatRecord*);   // 0x0000000140250EA0
Record_1401B7560* sub_000000014006CD90(unsigned char, int);   // 0x000000014006CD90
int sub_00000001401B7560(unsigned char, int);   // 0x00000001401B7560
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char, Object_1402019A0*, int, int, int);   // 0x00000001402C1610

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Skill_140CCF180* GetSkill(Unit_140CCF180* pUnit, int nSkill)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (Skill_140CCF180* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
    {
        if (pSkill->pRecord->nId == nSkill && pSkill->nOwner == -1)
            return pSkill;
    }
    return nullptr;
}

inline int GetLevel(Unit_140CCF180* pUnit, Skill_140CCF180* pSkill)
{
    if (!pSkill)
        return 0;
    const unsigned char nVersion = pUnit->nVersion;
    const int nLevel = pSkill->nLevel;
    _ReadWriteBarrier();   // non-original: keeps the level's load before the table check
    int* pMax = DATATBLS_GetDataTables(nVersion)->pLimit_1500;
    int nResult = nLevel > 0 ? nLevel : 0;
    if (nResult < *pMax)
        return nResult;
    // non-original: volatile read, keeps the original's second load behind the branch
    return *(int volatile*)pMax;
}

inline bool HasState(Unit_140CCF180* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nFlagCount)
        return false;
    StatList_140CCF180* pStats = pUnit->pStats;
    if (!pStats || pStats->nFlags >= 0)
        return false;
    if (pStats->aStates[nState >> 5] & (1 << (nState & 31)))
        return true;
    return false;
}

inline bool HasUnitState(Unit_140CCF180* pUnit, int nState)
{
    switch (pUnit->nType)
    {
    case 0:
    case 1:
    case 3:
        return HasState(pUnit, nState);
    }
    return false;
}

// Whether the player can put a point into the skill: enough skill points for its cost at the level it has, that level
// not above the skill's own maximum, and not in state 54 (players, monsters and missiles are asked for states).
// 0x0000000140CCF180
bool sub_0000000140CCF180(int nSkill)
{
    bool bResult = false;
    Unit_140CCF180* pUnit = reinterpret_cast<Unit_140CCF180*>(sub_0000000140073B10(g_PlayerIndex));
    if (pUnit)
    {
        const unsigned char nVersion = pUnit->nVersion;
        StatRecord* pStat = sub_00000001400F94C0(nVersion, 5);
        if (pStat && pUnit->pStats)
        {
            int nPoints = BaseStat(reinterpret_cast<StatList*>(pUnit->pStats), 5 << 16, pStat);
            if (nPoints > 0)
            {
                Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkill);
                if (pRecord)
                {
                    int nLevel = GetLevel(pUnit, GetSkill(pUnit, nSkill));
                    if ((pRecord->nPointsCalc == -1 || nPoints >= sub_00000001402C1610(nVersion, reinterpret_cast<Object_1402019A0*>(pUnit), pRecord->nPointsCalc, nSkill, nLevel))
                        && nLevel <= sub_00000001401B7560(nVersion, pRecord->nId) && !HasUnitState(pUnit, 54))
                        bResult = true;
                    else
                        bResult = false;
                }
            }
        }
    }
    return bResult;
}
