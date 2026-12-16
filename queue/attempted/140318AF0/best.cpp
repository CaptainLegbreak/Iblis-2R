#include "D2Assert.h"

struct Unit
{
    unsigned char _unk0x00[0x1BD];
    unsigned char tableIndex;
};

struct SkillsTxt_140318AF0
{
    unsigned char _unk0x00[0x34];
    unsigned char nField34;
    unsigned char _unk0x35[0x3];
    short wItemType;
};

struct Skill_140318AF0
{
    SkillsTxt_140318AF0* pSkillsTxt;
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

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

bool sub_0000000140291B00(Unit* pUnit, void* pSkill);   // 0x0000000140291B00

// 0x0000000140318AF0
int sub_0000000140318AF0(Unit* pUnit, Skill_140318AF0* pSkill)
{
    if (!pSkill)
        return 0;

    SkillsTxt_140318AF0* pSkillsTxt = pSkill->pSkillsTxt;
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
    D2DataTablesStrc* pTables = g_0000000141E14C40[nVersion].pDataTables;
    int nCount = pTables->nItemTypesTxtRecordCount;
    if (nItemType >= nCount || 0x30 >= nCount)
        return 0;

    if (!(pTables->pItemTypesEquivTable[nItemType * pTables->nItemTypesIndexStride + 1] & 0x10000))
        return 0;

    if (pSkillsTxt->nField34 != 2)
        return 0;

    if (!sub_0000000140291B00(pUnit, pSkill))
        return 0;

    return 1;
}
