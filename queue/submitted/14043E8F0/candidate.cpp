// Sets a minion's skill level from that of its owner's skill; 1 when it has no owner or the owner lacks the skill.
#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2GameStrc;

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x30];
    int nSkillLevel;                        // 0x40
    char _unk0x44[0x8];
    int nOwnerGUID;                         // 0x4C
    char _unk0x50[0x4];
    int nCharges;                           // 0x54
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2AiControlStrc
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                       // 0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0xE8];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0xB5];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2ExperienceTxt
{
    int nMaxLevel;                          // 0x00
};

struct D2DataTablesStrc
{
    char _unk0x00[0x14E0];
    D2ExperienceTxt* pLimit_1500;           // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

struct AiCommand_14043E8F0
{
    char _unk0x00[0x4C];
    int nSkillLevel;                        // 0x4C
};

struct AiSkillTxt_14043E8F0
{
    char _unk0x00[0xBA];
    short nSkillId;                         // 0xBA
};

struct AiTick_14043E8F0
{
    AiCommand_14043E8F0* pCommand;          // 0x00
    char _unk0x08[0x20];
    AiSkillTxt_14043E8F0* pMonStats;        // 0x28
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same object, seen through the types this unit names

static __forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

static inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

static inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    return pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;
}

static inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (!pAiControl)
        return nullptr;
    if (!pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

static inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nCharges == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}

static inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

// 0x000000014043E8F0
void sub_000000014043E8F0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTick_14043E8F0* pTick)
{
    AiCommand_14043E8F0* pCommand = pTick->pCommand;
    pCommand->nSkillLevel = 1;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner)
        return;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pOwner, pTick->pMonStats->nSkillId);
    if (pSkill)
        pCommand->nSkillLevel = SKILLS_GetSkillLevel(pOwner, pSkill, 1);
}
