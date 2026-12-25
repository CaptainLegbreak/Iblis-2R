#include "D2Assert.h"
#include <stddef.h>
#include "D2R/SkillLevel.h"

struct Record_1401B7560
{
    short nId;                              // 0x000
    char unk0x002[0x184 - 0x002];
    short nMostLevel;                       // 0x184
    char unk0x186[0x210 - 0x186];
    int nPointsCalc;                        // 0x210
    char unk0x214[0x2EC - 0x214];
};
struct Skill_140C540A0
{
    Record_1401B7560* pRecord;              // 0x00
    Skill_140C540A0* pNext;                 // 0x08
    char unk0x10[0x40 - 0x10];
    int nLevel;                             // 0x40
    char unk0x44[0x4C - 0x44];
    int nOwner;                             // 0x4C
};
struct SkillList_140C540A0
{
    Skill_140C540A0* pFirst;
};
struct StatList_140C540A0
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char unk0x20[0xAF0 - 0x20];
    unsigned int aStates[2];                // 0xAF0
};
struct Unit_140C540A0
{
    int nType;                              // 0x000
    char unk0x004[0x88 - 0x04];
    StatList_140C540A0* pStats;                       // 0x088
    char unk0x090[0x100 - 0x90];
    SkillList_140C540A0* pSkills;           // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nFlagCount;                         // 0x298
    char unk0x29C[0x11B0 - 0x29C];
    Record_1401B7560* pRecords_11E8;        // 0x11B0
    unsigned long long nRecords_11F0;       // 0x11B8
    char unk0x11C0[0x14E0 - 0x11C0];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit;
struct StatList;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
int BaseStat(StatList*, int, StatRecord*);   // 0x000000014020BB00
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
struct Object_1401B5340;
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline Skill_140C540A0* GetSkill(Unit_140C540A0* pUnit, int nSkill)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (Skill_140C540A0* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
    {
        if (pSkill->pRecord->nId == nSkill && pSkill->nOwner == -1)
            return pSkill;
    }
    return nullptr;
}

static __forceinline int GetLevel(Unit_140C540A0* pUnit, Skill_140C540A0* pSkill)
{
    if (!pSkill)
        return 0;
    const int nLevel = pSkill->nLevel;
    // non-original, no code: an empty loop. It keeps the level's load before the table check.
    for (int nOnce = 1; nOnce; --nOnce) {}
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nVersion));
}

// The highest level of a skill, 20 where the table gives none.
static __forceinline int GetMostLevel(unsigned char nVersion, int nId)
{
    const D2DataTablesStrc* const pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nId >= 0 && (unsigned long long)nId < pDataTables->nRecords_11F0)
    {
        int nMost = pDataTables->pRecords_11E8[nId].nMostLevel;
        if (nMost <= 0)
            nMost = 20;
        return nMost;
    }
    return 20;
}

inline bool HasState(Unit_140C540A0* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nFlagCount)
        return false;
    StatList_140C540A0* pStats = pUnit->pStats;
    if (!pStats || pStats->nFlags >= 0)
        return false;
    if (pStats->aStates[nState >> 5] & (1 << (nState & 31)))
        return true;
    return false;
}

inline bool HasUnitState(Unit_140C540A0* pUnit, int nState)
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
// 0x0000000140C540A0
bool sub_0000000140C540A0(int nSkill)
{
    bool bResult = false;
    Unit_140C540A0* pUnit = reinterpret_cast<Unit_140C540A0*>(sub_000000014006B290(g_PlayerIndex));
    if (pUnit)
    {
        const unsigned char nVersion = pUnit->nVersion;
        StatRecord* pStat = sub_00000001400DD5D0(nVersion, 5);
        if (pStat && pUnit->pStats)
        {
            int nPoints = BaseStat(reinterpret_cast<StatList*>(pUnit->pStats), 5 << 16, pStat);
            if (nPoints > 0)
            {
                Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkill);
                if (pRecord)
                {
                    int nLevel = GetLevel(pUnit, GetSkill(pUnit, nSkill));
                    if ((pRecord->nPointsCalc == -1 || nPoints >= sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->nPointsCalc, nSkill, nLevel))
                        && nLevel <= GetMostLevel(nVersion, pRecord->nId) && !HasUnitState(pUnit, 54))
                        bResult = true;
                    else
                        bResult = false;
                }
            }
        }
    }
    return bResult;
}
