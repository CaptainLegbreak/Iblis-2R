#include "D2Assert.h"
#include <algorithm>

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char pad08[0x38 - 0x08];
    int nSkillLevel;                        // 0x38
    char pad3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
};

struct D2SkillListStrc
{
    char pad00[0x18];
    D2SkillStrc* pUsedSkill;               // 0x18
};

struct D2MonsterDataStrc
{
    char pad00[0x54];
    int nOwnerId;                           // 0x54
};

struct Unit
{
    int type;                               // 0x00
    char pad04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char pad18[0x100 - 0x18];
    D2SkillListStrc* pPath;                 // 0x100
    char pad108[0x124 - 0x108];
    unsigned int flags;                     // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc
{
    char pad00[0x1500];
    int* pLimit_1500;                       // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
extern int g_PlayerIndex;                       // 0x0000000141EBE5EC

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
int sub_0000000140292180(Unit* pUnit, D2SkillStrc* pSkill, bool bOther);   // 0x0000000140292180
// iblis: differs registry prototype takes (Game_140291B00*, Entry_140291B00*, int); the call passes a unit, its skill and a byte flag
int sub_00000001401BA2A0(Unit* pUnit, int nSkillId, int nSkillLevel, int nArg3, bool bArg4);   // 0x00000001401BA2A0

inline Unit* GetOwner(Unit* pUnit)
{
    if (pUnit->type == 1 && pUnit->pMonsterData && pUnit->pMonsterData->nOwnerId != -1)
        return sub_000000014006DD30(pUnit->pMonsterData->nOwnerId, 0);
    return nullptr;
}

// 0x00000001401BA680
int sub_00000001401BA680(Unit* pUnit)
{
    D2_ASSERT(pUnit);

    if (!pUnit->pPath)
        return 0;

    D2SkillStrc* pSkill = pUnit->pPath->pUsedSkill;
    if (!pSkill)
        return 0;

    int nSkillId = pSkill->pSkillsTxt->nSkillId;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);

    bool bOther = pUnit != pPlayer && (!(pUnit->flags & 0x200) || GetOwner(pUnit) != pPlayer);

    int nLevel = pSkill->nSkillLevel;
    if (pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(pUnit, pSkill, bOther);

    D2_ASSERT(pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    int* pLimit = g_aDataTables[pUnit->tableIndex].pDataTables->pLimit_1500;
    int nResult = nLevel > 0 ? nLevel : 0;
    if (nResult >= *pLimit)
        nResult = *(const volatile int*)pLimit;

    return sub_00000001401BA2A0(pUnit, nSkillId, nResult, 0, true);
}
