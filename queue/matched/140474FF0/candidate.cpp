// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;

struct D2SkillsTxt
{
    short nSkillId;                         // 0x000
    char unk0x002[0x19E];
    int dwCalc1A0;                          // 0x1A0
    int dwCalc1A4;                          // 0x1A4
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x4];
    int nFlags;                             // 0x14
    char unk0x18[0x20];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4];
    int nVariant;                           // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0xF4];
    D2SkillListStrc* pHolder;               // 0x100
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0x11F0];
    int nSkillCount;                      // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
int sub_0000000140475170(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140475170
// iblis: differs the only other unit declares it without parameters; its body takes these four
int sub_0000000140472120(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140472120

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromUnitAndId(D2UnitStrc* pUnit, int nSkillId, int nVariant)
{
    D2_ASSERT(pUnit);
    D2SkillStrc* pBest = nullptr;
    if (pUnit->pHolder)
    {
        for (D2SkillStrc* pSkill = pUnit->pHolder->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nVariant == nVariant)
            {
                if (!pBest)
                    pBest = pSkill;
                else if (pSkill->nOwnerGUID == -1)
                    pBest = pSkill;
                else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                    pBest = pSkill;
            }
        }
    }
    return pBest;
}

// Leap Attack of the Colossal Ancients: the base skill, then the follow-up skill its calculations name.
// 0x0000000140474FF0
int sub_0000000140474FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nResult = sub_0000000140475170(pGame, pUnit, nSkillId, nSkillLevel);
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromUnitAndId(pUnit, nSkillId, 0);
    const int nFollowUpSkill = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkill->pSkillsTxt->dwCalc1A0, nSkillId, nSkillLevel);
    const int nFollowUpLevel = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkill->pSkillsTxt->dwCalc1A4, nSkillId, nSkillLevel);
    if (nFollowUpSkill > 0 && nFollowUpSkill < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nSkillCount)
        sub_0000000140472120(pGame, pUnit, nFollowUpSkill, nFollowUpLevel);
    return nResult;
}
