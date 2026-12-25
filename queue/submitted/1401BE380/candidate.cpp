#include "D2Assert.h"
struct StatList;
struct Record_1400DD5D0;
struct StatRecord;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x80];
    StatList* stats;                    // 0x088
    char unk0x90[0x94];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x95];
    unsigned char nVersion;                 // 0x1BD
};
struct D2SkillsTxtStrc
{
    char unk0x00[0x24];
    unsigned char nFlags;                   // 0x24
    char unk0x25[0x11B];
    short aCltMissile[1];                   // 0x140
    char unk0x142[0x4E];
    int aCltCalc[5];                        // 0x190
};
struct D2DataTablesStrc
{
    char unk0x00[0x1128];
    int nMissilesTxtRecordCount;            // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

D2SkillsTxtStrc* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs this unit declares it on its own view of the same types
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
int sub_000000014028F730(D2UnitStrc* pUnit);   // 0x000000014028F730
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E7C0
D2UnitStrc* PLAYER_GetWeaponForSkill(D2UnitStrc* pUnit);   // 0x000000014023B720
unsigned short sub_000000014022D2B0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014022D2B0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* stats, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
bool sub_00000001401BE060(D2UnitStrc* pUnit, D2SkillsTxtStrc* pSkillsTxt, int nSkillId, int nLevel, int nCount, int nMissile, bool bFlag);   // 0x00000001401BE060

static __forceinline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
static __forceinline int GetMissilesCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nMissilesTxtRecordCount;
}
static __forceinline int GetTotalStat(D2UnitStrc* unit, int stat, unsigned short layer)
{
    StatList* stats = unit->stats;
    if (!stats)
        return 0;
    Record_1400DD5D0* record = sub_00000001400DD5D0(unit->nVersion, stat);
    if (!record)
        return 0;
    return sub_000000014020BB70(stats, (stat << 16) + layer, reinterpret_cast<StatRecord*>(record));
}
static __forceinline int GetWeaponClass(D2UnitStrc* pUnit)
{
    D2UnitStrc* pWeapon = PLAYER_GetWeaponForSkill(pUnit);
    return pWeapon ? sub_000000014022D2B0(pWeapon->nVersion, pWeapon->dwClassId) : 0;
}

// The missile that the unit's bow or crossbow shoots, and through pLevel the level that its magic or explosive arrows have.
static __forceinline int GetRangedMissile(D2UnitStrc* pUnit, int* pLevel)
{
    if (!pUnit)
        return 0;
    if (pUnit->dwUnitType != 0)
    {
        int nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x9D, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 0x1B;
        }
        nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x9E, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 0x29;
        }
        return 0;
    }
    const int nClass = GetWeaponClass(pUnit);
    if (nClass == 1)
    {
        int nLevel = GetTotalStat(pUnit, 0x9D, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 0x1B;
        }
        nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x9E, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 0x29;
        }
        return 0;
    }
    if (nClass == 7)
    {
        int nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x9D, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 0x1B;
        }
        nLevel = STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 0x9E, 0);
        if (nLevel > 0)
        {
            if (pLevel)
                *pLevel = nLevel;
            return 0x29;
        }
        return 0x1F;
    }
    return -1;
}

// Client side of a skill that shoots its missiles together: how many there are comes from the skill's fifth formula.
// 0x00000001401BE380
int sub_00000001401BE380(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    D2SkillsTxtStrc* pSkillsTxt = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (pUnit)
        pUnit->dwFlags |= 0x40;
    const int nCount = sub_000000014028D240(nVersion, pUnit, pSkillsTxt->aCltCalc[4], nSkillId, nLevel);
    if (nCount <= 0)
        return 0;
    if (pSkillsTxt->aCltMissile[0] > -1 && pSkillsTxt->aCltMissile[0] < GetMissilesCount(nVersion))
        return sub_00000001401BE060(pUnit, pSkillsTxt, nSkillId, nLevel, nCount, pSkillsTxt->aCltMissile[0], pSkillsTxt->nFlags >> 1 & 1);
    if (sub_000000014028F730(pUnit))
    {
        const int nMissile = GetRangedMissile(pUnit, &nLevel);
        return sub_00000001401BE060(pUnit, pSkillsTxt, nSkillId, nLevel, nCount, nMissile, false);
    }
    return 1;
}
