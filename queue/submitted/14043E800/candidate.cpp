#include "D2R/SkillLevel.h"
#include "D2Assert.h"
struct D2SkillStrc
{
    char pad00[0x40];
    int nSkillLevel;                        // 0x40
    char pad44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
};
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnk; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int SKILLS_GetBonusSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the same objects under the type names this unit uses
struct Record_14043E800
{
    char pad00[0x4C];
    int nValue;                             // 0x4C
};
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int GetSkillLevel_14043E800(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    int nResult = 1;
    if (pUnit)
    {
        if (pSkill)
        {
            int nLevel = pSkill->nSkillLevel;
            if (pSkill->nOwnerGUID == -1)
                nLevel += SKILLS_GetBonusSkillLevel(pUnit, pSkill, 0);
            D2DataTablesStrc* pTables = DATATBLS_GetDataTables(pUnit->nItemsTxtVersion);
            nResult = SKILLS_CapSkillLevel(nLevel, pTables);
        }
        else
            nResult = 0;
    }
    return nResult;
}

// A third of the record's value and half the skill's level, at least one.
// 0x000000014043E800
int sub_000000014043E800(void* pUnused, D2UnitStrc* pUnit, D2SkillStrc* pSkill, Record_14043E800** ppRecord)
{
    const int nLevel = GetSkillLevel_14043E800(pUnit, pSkill);
    const int nResult = (*ppRecord)->nValue / 3 + nLevel / 2;
    return nResult > 1 ? nResult : 1;
}
