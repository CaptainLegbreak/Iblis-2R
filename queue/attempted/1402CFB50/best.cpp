#include "D2Assert.h"

struct Unit
{
    unsigned char _unk0x00[0x1BD];
    unsigned char tableIndex;
};

struct SkillsTxt_1402CFB50
{
    unsigned char _unk0x00[0x34];
    unsigned char nField34;
    unsigned char _unk0x35[0x3];
    short wItemType;
};

struct Skill_1402CFB50
{
    SkillsTxt_1402CFB50* pSkillsTxt;
};

struct D2DataTablesStrc
{
    unsigned char _unk0x00[0x1370];
    int nItemTypesTxtRecordCount;
    unsigned char _unk0x1374[0x0C];
    int nItemTypesIndexStride;
    unsigned char _unk0x1384[0x04];
    unsigned int* pItemTypesEquivTable;
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

bool sub_000000014024AAB0(Unit* pUnit, void* pSkill);   // 0x000000014024AAB0

// 0x00000001402CFB50
int sub_00000001402CFB50(Unit* pUnit, Skill_1402CFB50* pSkill)
{
    if (!pSkill)
        return 0;

    SkillsTxt_1402CFB50* pSkillsTxt = pSkill->pSkillsTxt;
    if (!pSkillsTxt)
        return 0;

    short wItemType = pSkillsTxt->wItemType;
    if (wItemType <= 0)
        return 0;

    int nItemType = wItemType;
    unsigned char nVersion = 0;
    if (pUnit)
        nVersion = pUnit->tableIndex;

    if (nItemType < 0)
        return 0;

    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_0000000141D259C0[nVersion].pDataTables;
    int nCount = pTables->nItemTypesTxtRecordCount;
    if (nItemType >= nCount || 0x30 >= nCount)
        return 0;

    if (!(pTables->pItemTypesEquivTable[nItemType * pTables->nItemTypesIndexStride + 1] & 0x10000))
        return 0;

    if (pSkillsTxt->nField34 != 2)
        return 0;

    if (!sub_000000014024AAB0(pUnit, pSkill))
        return 0;

    return 1;
}
