// After Iblis-Codex's INV_AppendThrowDamage (1.14d, Source/D2Client/UI/inv.cpp): the throw damage line of a throwing
// item, with Holy Shield's bonus added for a shield (type 0x33) while the player has the state. UTF-8 in D2R.
#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct SkillsTxt_1402150F0
{
    short nSkillId;                             // 0x00
};
struct Skill_1402150F0
{
    SkillsTxt_1402150F0* pSkillsTxt;            // 0x00
    Skill_1402150F0* pNextSkill;                // 0x08
    char unk0x10[0x28];
    int nSkillLevel;                            // 0x38
    char unk0x3C[8];
    int nOwnerGUID;                             // 0x44
    char unk0x48[4];
    int bExcluded;                              // 0x4C
};
struct SkillList_1402150F0
{
    Skill_1402150F0* pFirstSkill;               // 0x00
};
struct StatListEx_1402150F0
{
    char unk0x000[0x1C];
    int dwFlags;                                // 0x1C
    char unk0x020[0xB30 - 0x20];
    unsigned int StatFlags[8];                  // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                             // 0x000
    char unk0x004[0x84];
    StatListEx_1402150F0* stats;                // 0x088
    char unk0x090[0x70];
    SkillList_1402150F0* pSkills;               // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char nVersion;                     // 0x1BD
};
struct D2DataTablesStrc
{
    char aPad0000[0x2D0];
    int nStatesTxtRecordCount;                  // 0x2D0
    char aPad02D4[0x1500 - 0x2D4];
    const void* pLimit_1500;                    // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;              // 0x00
    void* pUnused;                              // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct D2ItemsTxt
{
    char unk0x000[0x10F];
    unsigned char nMinDam;                      // 0x10F
    unsigned char nMaxDam;                      // 0x110
};
struct StringView_1401EB9D0{const char* data;unsigned long long size;};

D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int IsA(void* pObject, int nType);   // 0x0000000140273980
int sub_0000000140292180(D2UnitStrc* pUnit, Skill_1402150F0* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the same objects, seen through the types this unit names
int SKILLS_GetMinPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bFlag);   // 0x0000000140292F40
int SKILLS_GetMaxPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bFlag);   // 0x0000000140293180
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
int sub_0000000140183B50(char* szBuffer, const char* szFormat, ...);   // 0x0000000140183B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

inline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// The unit's best skill of this id: one of its own first, then the highest level.
__forceinline Skill_1402150F0* GetHighestLevelSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    Skill_1402150F0* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    Skill_1402150F0* pBest = nullptr;
    do
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && !pSkill->bExcluded)
        {
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pBest = pSkill;
            else if (pBest->nOwnerGUID != -1 && pSkill->nSkillLevel > pBest->nSkillLevel)
                pBest = pSkill;
        }
        pSkill = pSkill->pNextSkill;
    } while (pSkill);
    return pBest;
}

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount <= nState)
        return false;
    StatListEx_1402150F0* pStatListEx = pUnit->stats;
    return pStatListEx && pStatListEx->dwFlags < 0 && (pStatListEx->StatFlags[nState >> 5] & (1u << (nState & 31)));
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, Skill_1402150F0* pSkill)
{
    int nLevel = pSkill->nSkillLevel;
    if (pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    return SKILLS_CapSkillLevel(nLevel, GetDataTables(pUnit->nVersion));
}

// 0x00000001402150F0
void sub_00000001402150F0(unsigned char nVersion, D2UnitStrc* pItem, char* szText, D2ItemsTxt* pItemsTxt)
{
    char szLine[0x400] = {};
    StringView_1401EB9D0 view;
    int nMin = pItemsTxt->nMinDam;
    int nMax = pItemsTxt->nMaxDam;
    if (IsA(pItem, 0x33))
    {
        D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        Skill_1402150F0* pSkill = GetHighestLevelSkill(pPlayer, 0x75);
        if (pSkill && STATES_CheckState(pPlayer, 0x65))
        {
            const int nLevel = SKILLS_GetSkillLevel(pPlayer, pSkill);
            nMin += SKILLS_GetMinPhysDamage(nVersion, pPlayer, 0x75, nLevel, 1) >> 8;
            nMax += SKILLS_GetMaxPhysDamage(nVersion, pPlayer, 0x75, nLevel, 1) >> 8;
        }
        view = { "ItemStats1o", 0xB };
        sub_0000000140183B50(szLine, (const char*)sub_00000001404C3C50(&view), nMin, nMax);
    }
    if (IsA(pItem, 0xF))
    {
        view = { "ModStre10k", 0xA };
        sub_0000000140183B50(szLine, (const char*)sub_00000001404C3C50(&view), nMin, nMax);
    }
    sub_0000000140BC5F20(szText, 0x400, szLine);
    view = { "newline", 7 };
    sub_0000000140BC5F20(szText, 0x400, (const char*)sub_00000001404C3C50(&view));
}
