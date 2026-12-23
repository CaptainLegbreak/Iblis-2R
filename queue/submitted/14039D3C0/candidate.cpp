#include "D2Assert.h"

struct D2GameStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2AiControlStrc
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                        // 0x68
    int dwOwnerTypeEx;                        // 0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};

struct D2StatListStrc
{
    char _unk0x00[0x08];
    int dwOwnerTypeEx;                        // 0x08
    int dwOwnerId;                          // 0x0C
    char _unk0x10[0x1C - 0x10];
    unsigned int dwFlags;                   // 0x1C
    char _unk0x20[0x68 - 0x20];
    D2StatListStrc* pPrevLink;              // 0x68
};

struct D2StatListExStrc : D2StatListStrc
{
    char _unk0x70[0xD0 - 0x70];
    D2StatListStrc* pMyLastList;            // 0xD0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListExStrc* stats;          // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2DataTablesStrc
{
    char _unk0x00[0x3F8];
    const unsigned int* pExpStateMask;      // 0x3F8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
int sub_000000014029D720(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x000000014029D720
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == UNIT_MONSTER && pUnit->pMonsterData)
    {
        return pUnit->pMonsterData->pAiControl;
    }
    return nullptr;
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != UNIT_MONSTER)
    {
        return nullptr;
    }
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (!pAiControl)
    {
        return nullptr;
    }
    if (!pAiControl->pGame)
    {
        return nullptr;
    }
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

__forceinline int STATES_CheckStateMaskExpOnUnit(D2UnitStrc* pUnit)
{
    return sub_000000014029D720(pUnit, DATATBLS_GetDataTables(pUnit->nDataSet)->pExpStateMask);
}

inline D2StatListStrc* STATLIST_FindStatListByFlag(D2StatListStrc* pStatList, unsigned int nFlag)
{
    if (pStatList)
    {
        if (pStatList->dwFlags & 0x80000000)
        {
            pStatList = static_cast<D2StatListExStrc*>(pStatList)->pMyLastList;
        }
        while (pStatList)
        {
            if (nFlag & pStatList->dwFlags)
            {
                return pStatList;
            }
            pStatList = pStatList->pPrevLink;
        }
    }
    return nullptr;
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    D2StatListExStrc* pStatListEx = pUnit->stats;
    if (!pStatListEx)
    {
        return nullptr;
    }
    if (!(pStatListEx->dwFlags & 0x80000000))
    {
        return nullptr;
    }
    return STATLIST_FindStatListByFlag(pStatListEx, nFlag);
}

// The player who gets the experience: the attacker, its owner, or whoever put an experience state on either side.
// After Iblis-Codex's SUNITDMG_GetExperienceOwner.
// 0x000000014039D3C0
D2UnitStrc* SUNITDMG_GetExperienceOwner(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    if (!pAttacker)
    {
        return nullptr;
    }
    switch (pAttacker->dwUnitType)
    {
    case UNIT_MONSTER:
    {
        D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pAttacker);
        const int bExp = STATES_CheckStateMaskExpOnUnit(pAttacker);
        D2StatListStrc* pStatList = nullptr;
        if (bExp)
        {
            pStatList = STATLIST_GetStatListFromUnitAndFlag(pAttacker, 0x800);
        }
        if (pDefender && STATES_CheckStateMaskExpOnUnit(pDefender))
        {
            pStatList = STATLIST_GetStatListFromUnitAndFlag(pDefender, 0x800);
        }
        if (pStatList)
        {
            pOwner = sub_00000001403772D0(pGame, pStatList->dwOwnerTypeEx, pStatList->dwOwnerId);
        }
        if (pOwner && pOwner->dwUnitType == UNIT_PLAYER)
        {
            return pOwner;
        }
        return nullptr;
    }
    case UNIT_PLAYER:
        return pAttacker;
    }
    return nullptr;
}
