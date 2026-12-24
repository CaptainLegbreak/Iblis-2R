#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;              // 0x00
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
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};

struct D2UnitStrc
{
    char _unk0x00[0x100];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_14006E6C0
{
    char _unk0x00[0x12];
    unsigned short nManaFunction;           // 0x12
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

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
typedef void (*SKILLDESCFUNCTION)(unsigned char nDataSet, D2UnitStrc* pUnit, D2SkillStrc* pSkill, D2SkillsTxt* pSkillsTxt, int nSkillLevel, int* pMin, int* pMax, int* pExtra, int* pShift);

extern SKILLDESCFUNCTION g_000000014156DB98[6];   // 0x000000014156DB98
Record_14006E6C0* sub_000000014006E6C0(unsigned char nVersion, int nId);   // 0x000000014006E6C0
int sub_000000014024B130(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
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
        nLevel += sub_000000014024B130(pUnit, pSkill, 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

// non-original: the unit comes in a one-member struct (the same register), which gives the original's register choice
struct UnitArg
{
    D2UnitStrc* p;                          // 0x00
};

// The least damage of the skill on a unit's left or right hand, by the function its description names; 0 when it has none.
// 0x00000001401CFD50
int sub_00000001401CFD50(UnitArg tUnit, bool bLeftSkill)
{
    if (!tUnit.p)
    {
        return 0;
    }

    D2SkillListStrc* pSkills = tUnit.p->pSkills;
    struct SkillArg
    {
        D2SkillStrc* p;
    } tSkill;
    tSkill.p = bLeftSkill ? pSkills->pLeftSkill : pSkills->pRightSkill;
    if (!tSkill.p)
    {
        return 0;
    }

    D2SkillsTxt* pSkillsTxt = tSkill.p->pSkillsTxt;
    if (!pSkillsTxt)
    {
        return 0;
    }

    const unsigned char nDataSet = tUnit.p->nDataSet;
    Record_14006E6C0* pSkillDescTxt = sub_000000014006E6C0(nDataSet, pSkillsTxt->nSkillId);
    if (!pSkillDescTxt)
    {
        return 0;
    }

    int nMin = 0;
    int nExtra = 0;
    int nMax;
    int nShift;
    if (pSkillDescTxt->nManaFunction < 6 && g_000000014156DB98[pSkillDescTxt->nManaFunction])
    {
        const int nSkillLevel = SKILLS_GetSkillLevel(tUnit.p, tSkill.p, 1);
        g_000000014156DB98[pSkillDescTxt->nManaFunction](nDataSet, tUnit.p, tSkill.p, pSkillsTxt, nSkillLevel, &nMin, &nMax, &nExtra, &nShift);
    }
    return nMin;
}
