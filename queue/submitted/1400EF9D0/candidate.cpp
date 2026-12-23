#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2DataTablesStrc
{
    char pad0000[0x1500];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Unit
{
    char aUnk000[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
struct SkillTxt_1400EF9D0
{
    short nSkillId;                         // 0x00
};
struct Skill_1400EF9D0
{
    SkillTxt_1400EF9D0* pTxt;               // 0x00
    char pad08[0x38 - 0x08];
    int nBaseLevel;                         // 0x38
    char pad3C[0x44 - 0x3C];
    int nOwnerGuid;                         // 0x44
};
struct Info_1400EF9D0
{
    int nSkillId;                           // 0x00
    char pad04[4];
    int nFlags;                             // 0x08
    char pad0C[0x20 - 0x0C];
    int nLevel;                             // 0x20
};
void* sub_000000014028FAC0(Unit*, int, int);   // 0x000000014028FAC0
int sub_00000001400EF850(Unit* pUnit, Skill_1400EF9D0** ppSkill, int nFlags);   // 0x00000001400EF850
struct Game_140291B00;
struct Entry_140291B00;
int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int SKILLS_GetSkillLevel(Unit* pUnit, Skill_1400EF9D0* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nBaseLevel;
    if (bBonus && pSkill->nOwnerGuid == -1)
    {
        nLevel += sub_0000000140292180(reinterpret_cast<Game_140291B00*>(pUnit), reinterpret_cast<Entry_140291B00*>(pSkill), 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->tableIndex));
}

inline int GetSkillId(const Skill_1400EF9D0* pSkill)
{
    if (!pSkill)
        return 0;
    return pSkill->pTxt->nSkillId;
}

// Refreshes the skill info: finds the unit's skill for it (an id change resets the flags and recomputes the level,
// base plus bonus unless owned, clamped to 0 and the table's maximum). Returns 0 when the skill check fails.
// 0x00000001400EF9D0
int sub_00000001400EF9D0(Unit* pUnit, Info_1400EF9D0* pInfo, Skill_1400EF9D0* pSkill)
{
    pSkill = static_cast<Skill_1400EF9D0*>(sub_000000014028FAC0(pUnit, pInfo->nSkillId, pInfo->nFlags));
    if (pSkill)
    {
        if (!sub_00000001400EF850(pUnit, &pSkill, 0))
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
