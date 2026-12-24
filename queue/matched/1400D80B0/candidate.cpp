#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2DataTablesStrc
{
    char pad0000[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Unit
{
    char aUnk000[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
struct SkillTxt_1400D80B0
{
    short nSkillId;                         // 0x00
};
struct Skill_1400D80B0
{
    SkillTxt_1400D80B0* pTxt;               // 0x00
    char pad08[0x40 - 0x8];
    int nBaseLevel;                         // 0x40
    char pad3C[0x4C - 0x44];
    int nOwnerGuid;                         // 0x4C
};
struct Info_1400D80B0
{
    int nSkillId;                           // 0x00
    char pad04[4];
    int nFlags;                             // 0x08
    char pad0C[0x20 - 0xC];
    int nLevel;                             // 0x20
};
void* sub_0000000140248AB0(Unit*, int, int);   // 0x0000000140248AB0
int sub_00000001400D7F30(Unit* pUnit, Skill_1400D80B0** ppSkill, int nFlags);   // 0x00000001400D7F30
struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pGame, Entry_14024AAB0* pEntry, int nFlags);   // 0x000000014024B130

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int SKILLS_GetSkillLevel(Unit* pUnit, Skill_1400D80B0* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nBaseLevel;
    if (bBonus && pSkill->nOwnerGuid == -1)
    {
        nLevel += SKILLS_GetBonusSkillLevel(reinterpret_cast<Game_14024AAB0*>(pUnit), reinterpret_cast<Entry_14024AAB0*>(pSkill), 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->tableIndex));
}

inline int GetSkillId(const Skill_1400D80B0* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->pTxt->nSkillId;
}

// Refreshes the skill info: finds the unit's skill for it (an id change resets the flags and recomputes the level,
// base plus bonus unless owned, clamped to 0 and the table's maximum). Returns 0 when the skill check fails.
// 0x00000001400D80B0
int sub_00000001400D80B0(Unit* pUnit, Info_1400D80B0* pInfo, Skill_1400D80B0* pSkill)
{
    pSkill = static_cast<Skill_1400D80B0*>(sub_0000000140248AB0(pUnit, pInfo->nSkillId, pInfo->nFlags));
    if (pSkill)
    {
        if (!sub_00000001400D7F30(pUnit, &pSkill, 0))
            return 0;
        int nOld = pInfo->nSkillId;
        pInfo->nSkillId = GetSkillId(pSkill);
        if (pInfo->nSkillId != nOld)
        {
            pInfo->nFlags = -1;
            pInfo->nLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
        }
    }
    return 1;
}
