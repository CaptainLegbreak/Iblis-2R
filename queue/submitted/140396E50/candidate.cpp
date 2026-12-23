// Picks the damage percentage for an attacker and defender pair (player, hireling, monster kinds) from a table.
#include <stdint.h>

struct Record_1402B5C00
{
    char unk0x00[0xC];
    int enabled;                            // 0x0C
};
struct Record_14006CAE0
{
    char unk0x00[0x3C];
    union
    {
        unsigned char nFlags3C;             // 0x3C
        unsigned int dwFlags3C;             // 0x3C
    };
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x11C];
    union
    {
        unsigned int dwFlags;               // 0x124
        struct
        {
            unsigned int unkFlags : 31;
            unsigned int bFlag31 : 1;
        };
    };
    char unk0x128[0x95];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct DamagePercentTable
{
    char unk0x00[0x2C];
    int nPlayerVsPlayer;                    // 0x2C
    int nPlayerVsHireling;                  // 0x30
    int nPlayerVsMonster;                   // 0x34
    char unk0x38[8];
    int nHirelingVsPlayer;                  // 0x40
    int nHirelingVsHireling;                // 0x44
    int nHirelingVsMonster;                 // 0x48
    char unk0x4C[4];
    int nMonsterVsPlayer;                   // 0x50
    int nMonsterVsHireling;                 // 0x54
    int nMonsterVsFlagged;                  // 0x58
    int nFlaggedVsPlayer;                   // 0x5C
};
struct DamagePercentContext
{
    char unk0x00[8];
    DamagePercentTable* pTable;             // 0x08
    D2UnitStrc* pAttacker;                  // 0x10
    D2UnitStrc* pDefender;                  // 0x18
};

Record_1402B5C00* sub_00000001402B5C00(uint8_t nVersion, int bHigh, int nId);   // 0x00000001402B5C00
Record_14006CAE0* sub_000000014006CAE0(uint8_t nVersion, int nId);   // 0x000000014006CAE0

inline bool IsPlayer(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0;
}

inline bool IsHireling(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_1402B5C00* pRecord = sub_00000001402B5C00(pUnit->nItemsTxtVersion, pUnit->nItemsTxtVersion != 1, pUnit->dwClassId);
        if (pRecord && pRecord->enabled)
            return true;
    }
    return false;
}

inline bool HasMonFlag80(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
        if (pRecord && (pRecord->dwFlags3C & 0x80))
            return true;
    }
    return false;
}

inline int HasMonFlag40(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
        if (pRecord)
            return pRecord->nFlags3C & 0x40;
    }
    return 0;
}

inline int HasUnitFlag(D2UnitStrc* pUnit)
{
    if (pUnit)
        return pUnit->bFlag31;
    return 0;
}

// 0x0000000140396E50
int sub_0000000140396E50(DamagePercentContext* pContext)
{
    if (!pContext->pAttacker || !pContext->pDefender || pContext->pAttacker == pContext->pDefender || !pContext->pTable)
        return 100;

    if (IsPlayer(pContext->pAttacker))
    {
        D2UnitStrc* pDefender = pContext->pDefender;
        if (IsPlayer(pDefender))
            return pContext->pTable->nPlayerVsPlayer;
        if (IsHireling(pDefender))
            return pContext->pTable->nPlayerVsHireling;
        if (HasMonFlag80(pContext->pDefender))
            return pContext->pTable->nPlayerVsMonster;
    }
    else if (IsHireling(pContext->pAttacker))
    {
        D2UnitStrc* pDefender = pContext->pDefender;
        if (IsPlayer(pDefender))
            return pContext->pTable->nHirelingVsPlayer;
        if (IsHireling(pDefender))
            return pContext->pTable->nHirelingVsHireling;
        if (HasMonFlag40(pContext->pDefender))
            return pContext->pTable->nHirelingVsMonster;
    }
    else if (HasMonFlag80(pContext->pAttacker))
    {
        D2UnitStrc* pDefender = pContext->pDefender;
        if (IsPlayer(pDefender))
            return pContext->pTable->nMonsterVsPlayer;
        if (IsHireling(pDefender))
            return pContext->pTable->nMonsterVsHireling;
        if (HasUnitFlag(pContext->pDefender))
            return pContext->pTable->nMonsterVsFlagged;
    }
    else
    {
        D2UnitStrc* pAttacker = pContext->pAttacker;
        if (HasUnitFlag(pAttacker) && !IsHireling(pAttacker) && IsPlayer(pContext->pDefender))
            return pContext->pTable->nFlaggedVsPlayer;
    }

    return 100;
}
