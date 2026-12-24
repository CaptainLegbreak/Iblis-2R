// Applies the attacker's defense-ignoring and defense-cutting stats to the defender's defense, and the demon and undead
// to-hit bonuses to the attack rating.
#include "D2Assert.h"
#include <stdint.h>

struct D2StatListStrc;
struct Record_1400DD5D0;
struct Record_14026DE80
{
    char unk0x00[0xC];
    int enabled;                            // 0x0C
};
struct Record_1400670E0
{
    char unk0x00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
    unsigned char nFlags3D;                 // 0x3D
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned char nTypeFlags;               // 0x1A
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[8];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x70];
    D2StatListStrc* pStatList;              // 0x088
    char unk0x090[0x12D];
    unsigned char nDataSet;                 // 0x1BD
};

int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x000000014020E7C0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, Record_1400DD5D0* pRecord);   // 0x000000014020BB70
Record_14026DE80* sub_000000014026DE80(uint8_t nVersion, int bHigh, int nId);   // 0x000000014026DE80
Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0

inline int STATLIST_GetTotalStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStatId);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, (nStatId << 16) + nLayer, pRecord);
}

__forceinline int STATLIST_UnitGetItemStatOrSkillStatValue_Inl(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    D2_ASSERT(pUnit);
    return STATLIST_GetTotalStatValue(pUnit->nDataSet, pUnit->pStatList, nStatId, nLayer);
}

inline bool MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, unsigned char nFlag)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData && (pMonsterData->nTypeFlags & nFlag))
            return 1;
    }
    return 0;
}

inline int MONSTERS_IsBoss(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nDataSet, pUnit->dwClassId);
        if (pRecord)
            return pRecord->nFlags3C & 0x40;
    }
    return 0;
}

inline int MONSTERS_IsHireling(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_14026DE80* pRecord = sub_000000014026DE80(pUnit->nDataSet, pUnit->nDataSet != 1, pUnit->dwClassId);
        if (pRecord && pRecord->enabled)
            return 1;
    }
    return 0;
}

inline int MONSTERS_IsDemon(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nDataSet, pUnit->dwClassId);
        if (pRecord && (pRecord->nFlags3D & 0x20))
            return 1;
    }
    return 0;
}

inline int MONSTERS_IsUndead(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nDataSet, pUnit->dwClassId);
        if (pRecord && ((pRecord->nFlags3D & 8) || (pRecord->nFlags3D & 0x10)))
            return 1;
    }
    return 0;
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

// 0x000000014034FFA0
void sub_000000014034FFA0(D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int* pToHit, int* pDefense)
{
    if (STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, 115, 0) && pDefender && pDefender->dwUnitType == 1
        && !MONSTERUNIQUE_CheckMonTypeFlag(pDefender, 0xA) && !MONSTERS_IsBoss(pDefender) && !MONSTERS_IsHireling(pDefender))
    {
        *pDefense = 0;
    }

    int nDefensePercent = STATLIST_UnitGetItemStatOrSkillStatValue_Inl(pAttacker, 116, 0);
    if (nDefensePercent > 0)
    {
        if (pDefender && (pDefender->dwUnitType == 0 || MONSTERS_IsBoss(pDefender) || MONSTERUNIQUE_CheckMonTypeFlag(pDefender, 2) || MONSTERS_IsHireling(pDefender)))
            nDefensePercent /= 2;


        int nPercent = nDefensePercent > 0 ? nDefensePercent : 0;
        nPercent = nPercent < 100 ? nPercent : 100;
        *pDefense = (*pDefense) - DATATBLS_ApplyRatio((*pDefense), nPercent, 100);
    }

    const int nDemonToHit = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, 123, 0);
    if (nDemonToHit && MONSTERS_IsDemon(pDefender))
        *pToHit += nDemonToHit;

    const int nUndeadToHit = STATLIST_UnitGetItemStatOrSkillStatValue_Inl(pAttacker, 124, 0);
    if (nUndeadToHit && MONSTERS_IsUndead(pDefender))
        *pToHit += nUndeadToHit;
}
