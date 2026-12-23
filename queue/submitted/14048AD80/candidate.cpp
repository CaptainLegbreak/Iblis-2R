#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2GameStrc;

struct D2AiControlStrc
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    unsigned int dwOwnerGUIDEx;             // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x100 - 0x18];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2SkillInfoStrc
{
    char _unk0x00[0x4C];
    int nValue;                             // 0x4C
};

struct D2MonStatsTxt
{
    char _unk0x00[0xBA];
    unsigned short wSkill;                  // 0xBA
};

struct D2SkillEventStrc
{
    D2SkillInfoStrc* pInfo;                 // 0x00
    char _unk0x08[0x28 - 0x08];
    D2MonStatsTxt* pMonStatsTxt;            // 0x28
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID);   // 0x00000001403772D0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the same object, seen through the types this unit names
void sub_000000014028FEF0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bRemove, int nLine);   // 0x000000014028FEF0
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140290290(D2UnitStrc* pUnit, int nId, unsigned int nValue);   // 0x0000000140290290
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140290350(D2UnitStrc* pUnit, int nId, unsigned int nValue);   // 0x0000000140290350
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, short nSkillId)
{
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
    {
        return nullptr;
    }
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pSkill->nOwnerGUID == -1)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
            {
                pHighestLevelSkill = pSkill;
            }
        }
    }
    return pHighestLevelSkill;
}

inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, short nSkillId, int nOwnerGUID)
{
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
        {
            return pSkill;
        }
    }
    return nullptr;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
    {
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
    {
        return nullptr;
    }

    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
    {
        return nullptr;
    }
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

// non-original: the unit comes in a one-member struct (the same register), which gives the original's register choice
struct UnitArg
{
    D2UnitStrc* p;                          // 0x00
};

// Sets the level a summoned monster's skill works at: its owner's level of the skill the monster names, or 1. The monster keeps its plain attack on both hands.
// 0x000000014048AD80
void sub_000000014048AD80(void* pContext, UnitArg tUnit, D2SkillEventStrc* pEvent)
{
    D2SkillInfoStrc* pInfo = pEvent->pInfo;
    pInfo->nValue = 1;

    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(tUnit.p);
    if (!pOwner || pOwner->dwUnitType != 0)
    {
        return;
    }

    const short nSkillId = pEvent->pMonStatsTxt->wSkill;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pOwner, nSkillId);
    if (pSkill)
    {
        pInfo->nValue = SKILLS_GetSkillLevel(pOwner, pSkill, 1);
    }

    if (!SKILLS_GetSkillById(tUnit.p, 0, -1))
    {
        // nothing reads the last argument and the link dropped it, whatever its value was
        sub_000000014028FEF0(tUnit.p, 0, 1, 0, 0x100);
    }
    sub_0000000140290290(tUnit.p, 0, 0xFFFFFFFF);
    sub_0000000140290350(tUnit.p, 0, 0xFFFFFFFF);
}
