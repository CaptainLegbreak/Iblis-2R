// Gives a minion the skill level of its owner to think with: the level the owner has in the skill that the monster's record
// names, bonuses included. The minion also gets its attack skill and has it ready in both hands.
#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2GameStrc;
struct D2SkillsTxt
{
    unsigned short nSkillId;                // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char aUnk10[0x30];
    int nLevel;                             // 0x40
    char aUnk44[0x8];
    int nOwnerGUID;                         // 0x4C
    char aUnk50[0x4];
    int nCharges;                           // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2AiControlStrc
{
    char aUnk00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char aUnk00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aUnk004[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char aUnk018[0xE8];
    D2SkillListStrc* pSkills;               // 0x100
    char aUnk108[0xB5];
    unsigned char tableIndex;               // 0x1BD
};
struct Control_14043F4C0
{
    char aUnk00[0x4C];
    int nSkillLevel;                        // 0x4C
};
struct MonStats_14043F4C0
{
    char aUnk00[0xBA];
    unsigned short nOwnerSkill;             // 0xBA
};
struct AiTick_14043F4C0
{
    Control_14043F4C0* pControl;            // 0x00
    char aUnk08[0x20];
    MonStats_14043F4C0* pMonStats;          // 0x28
};
struct D2DataTablesStrc
{
    char aUnk0000[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same function, seen through the types this unit names
void SKILLS_AssignSkill(void* pUnit, int nSkill, int nLevel, int nMode, int nUnused);   // 0x0000000140248F70
// iblis: differs this caller sets the whole registers for the level and the mode
struct Unit_140249320;
struct Unit_1402493E0;
void sub_0000000140249320(Unit_140249320* pUnit, int nId, unsigned int nValue);   // 0x0000000140249320
// iblis: differs an unsigned value here: as an int, the compiler shares its -1 with the owner checks and keeps it in a register, which the original does not
void sub_00000001402493E0(Unit_1402493E0* pUnit, int nId, unsigned int nValue);   // 0x00000001402493E0
// iblis: differs an unsigned value here: as an int, the compiler shares its -1 with the owner checks and keeps it in a register, which the original does not

static __forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
static __forceinline D2AiControlStrc* MONSTERS_GetAiControl(const D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
static __forceinline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (UNITS_GetType(pUnit) != 1)
        return nullptr;
    D2AiControlStrc* pControl = MONSTERS_GetAiControl(pUnit);
    if (!pControl)
        return nullptr;
    if (!pControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pControl->pGame, pControl->dwOwnerTypeEx, pControl->dwOwnerGUIDEx);
}
static __forceinline D2SkillStrc* SKILLS_GetHighestLevelSkill(D2UnitStrc* pUnit, const int& nSkillId, bool bCharges)
{
    D2SkillListStrc* pSkills = pUnit->pSkills;
    if (!pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pBest = nullptr;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && (bCharges || pSkill->nCharges == 0))
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nLevel > pBest->nLevel)
                pBest = pSkill;
        }
        pSkill = pSkill->pNextSkill;
    }
    return pBest;
}
static __forceinline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}
static __forceinline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    const int nBase = pSkill->nLevel;
    int nLevel = nBase;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel = nBase + SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
    const unsigned char nVersion = pUnit->tableIndex;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return SKILLS_CapSkillLevel(nLevel, g_aDataTables[nVersion].pDataTables);
}

// 0x000000014043F4C0
void sub_000000014043F4C0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiTick_14043F4C0* pTick)
{
    Control_14043F4C0* pControl = pTick->pControl;
    pControl->nSkillLevel = 1;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner || UNITS_GetType(pOwner) != 0)
        return;
    const int nSkillId = pTick->pMonStats->nOwnerSkill;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkill(pOwner, nSkillId, false);
    if (pSkill)
        pControl->nSkillLevel = SKILLS_GetSkillLevel(pOwner, pSkill, 1);
    if (!SKILLS_GetSkillById(pUnit, 0, -1))
        SKILLS_AssignSkill(pUnit, 0, 1, 0, 0);
    sub_0000000140249320(reinterpret_cast<Unit_140249320*>(pUnit), 0, 0xFFFFFFFF);
    sub_00000001402493E0(reinterpret_cast<Unit_1402493E0*>(pUnit), 0, 0xFFFFFFFF);
}
