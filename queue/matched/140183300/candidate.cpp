#include "D2R/SkillLevel.h"
#include "D2Assert.h"
#include <algorithm>

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char pad08[0x40 - 0x8];
    int nSkillLevel;                        // 0x40
    char pad3C[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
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
    char pad04[0x10 - 0x4];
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
    char pad00[0x14E0];
    int* pLimit_1500;                       // 0x14E0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_PlayerIndex;                       // 0x0000000141DD2314

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
int sub_000000014024B130(Unit* pUnit, D2SkillStrc* pSkill, bool bOther);   // 0x000000014024B130
// iblis: differs registry prototype takes (Game_14024AAB0*, Entry_14024AAB0*, int); the call passes a unit, its skill and a byte flag
int SKILLS_DoClientSkill(Unit* pUnit, int nSkillId, int nSkillLevel, int nArg3, bool bArg4);   // 0x0000000140182F20

inline Unit* GetOwner(Unit* pUnit)
{
    if (pUnit->type == 1 && pUnit->pMonsterData && pUnit->pMonsterData->nOwnerId != -1)
        return CLIENT_FindUnit(pUnit->pMonsterData->nOwnerId, 0);
    return nullptr;
}

// 0x0000000140183300
int sub_0000000140183300(Unit* pUnit)
{
    D2_ASSERT(pUnit);

    if (!pUnit->pPath)
        return 0;

    D2SkillStrc* pSkill = pUnit->pPath->pUsedSkill;
    if (!pSkill)
        return 0;

    int nSkillId = pSkill->pSkillsTxt->nSkillId;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);

    bool bOther = pUnit != pPlayer && (!(pUnit->flags & 0x200) || GetOwner(pUnit) != pPlayer);

    int nLevel = pSkill->nSkillLevel;
    if (pSkill->nOwnerGUID == -1)
        nLevel += sub_000000014024B130(pUnit, pSkill, bOther);

    D2_ASSERT(pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    int nResult = SKILLS_CapSkillLevel(nLevel, g_aDataTables[pUnit->tableIndex].pDataTables);

    return SKILLS_DoClientSkill(pUnit, nSkillId, nResult, 0, true);
}
