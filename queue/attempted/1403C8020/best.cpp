#include "D2Assert.h"

struct D2GameStrc;
struct D2StatListStrc;
struct StatRecord_1400F94C0;

struct D2MonsterDataStrc
{
    char _unk0x00[0x1A];
    unsigned char nTypeFlags;               // 0x1A
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* pStatListEx;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2DamageStrc
{
    char _unk0x00[0x04];
    unsigned short wResultFlags;            // 0x04
};

struct D2CrushingBlowStrc
{
    D2DamageStrc* pDamage;                  // 0x00
    int nDivisor;                           // 0x08
    int nPlayerDivisor;                     // 0x0C
    int nHirelingDivisor;                   // 0x10
    bool bMissile;                          // 0x14
};

struct Record_14006CAE0
{
    char _unk0x00[0x3C];
    unsigned char nFlags[4];                // 0x3C
};

struct Record_1402B5C00
{
    char _unk0x00[0x0C];
    int nId;                                // 0x0C
};

extern const int g_0000000141732A08[9];   // 0x0000000141732A08
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bExpansion, int nClassId);   // 0x00000001402B5C00
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
void sub_0000000140254410(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->pStatListEx;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

template <class T>
inline const T& D2Max(const T& a, const T& b)
{
    return a > b ? a : b;
}

template <class T>
inline const T& D2Min(const T& a, const T& b)
{
    return a < b ? a : b;
}

inline int MONSTERS_GetHirelingTypeId(D2UnitStrc* pUnit)
{
    const unsigned char nDataSet = pUnit->nDataSet;
    Record_1402B5C00* pRecord = sub_00000001402B5C00(nDataSet, nDataSet != 1, pUnit->dwClassId);
    if (!pRecord)
    {
        return 0;
    }
    return pRecord->nId;
}

inline int MONSTERS_IsBoss(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nDataSet, pUnit->dwClassId);
        if (pRecord)
        {
            return pRecord->nFlags[0] & 0x40;
        }
    }
    return 0;
}

inline int MONSTERUNIQUE_CheckMonTypeFlag(D2UnitStrc* pUnit, unsigned char nFlag)
{
    return pUnit->dwUnitType == 1 && pUnit->pMonsterData && (pUnit->pMonsterData->nTypeFlags & nFlag);
}

inline int MONSTER_GetHpBonus(int nPlayerCount)
{
    if (nPlayerCount < 9)
    {
        return g_0000000141732A08[nPlayerCount];
    }
    return (nPlayerCount - 2) * 50;
}

// Crushing blow: takes a share of the target's life, less against players, hirelings and bosses, and less again by its damage resistance.
// After Iblis-Codex's SKILLITEM_EventFunc16_CrushingBlow.
// 0x00000001403C8020
int SKILLITEM_ApplyCrushingBlow(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2CrushingBlowStrc* pArgs)
{
    int nDivisor;
    nDivisor = pArgs->nDivisor;
    if (pUnit)
    {
        if (pUnit->dwUnitType == 0)
        {
            nDivisor = pArgs->nPlayerDivisor;
        }
        else if (pUnit->dwUnitType == 1)
        {
            if (MONSTERS_GetHirelingTypeId(pUnit))
            {
                nDivisor = pArgs->nHirelingDivisor;
            }
            else
            {
                if (MONSTERS_IsBoss(pUnit) || MONSTERUNIQUE_CheckMonTypeFlag(pUnit, 2))
                {
                    nDivisor *= 2;
                }

                const int nPlayerCount = D2Max(1, STATLIST_UnitGetStatValue(pUnit, 100, 0));

                const int nHpBonus = MONSTER_GetHpBonus(nPlayerCount);
                if (nHpBonus)
                {
                    nDivisor += DATATBLS_ApplyRatio(nDivisor, nHpBonus, 100);
                }
            }
        }
    }

    nDivisor = pArgs->bMissile ? 2 * nDivisor : nDivisor;
    if (nDivisor <= 0)
    {
        return 0;
    }

    int nNewHp = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    int nCrushingBlowHp = nNewHp / nDivisor;

    const int nDamageResist = D2Min(STATLIST_UnitGetStatValue(pUnit, 36, 0), 100);

    if (nDamageResist > 0)
    {
        nCrushingBlowHp -= DATATBLS_ApplyRatio(nCrushingBlowHp, nDamageResist, 100);
    }

    nNewHp -= nCrushingBlowHp;
    nNewHp = nNewHp > 0 ? nNewHp : 0;
    sub_0000000140254410(pUnit, 6, nNewHp, 0);

    if (nNewHp <= 0 && pArgs->pDamage)
    {
        pArgs->pDamage->wResultFlags |= 2;
    }

    if (nCrushingBlowHp > 0)
    {
        UNITS_SetOverlay(pUnit, 147);
    }

    return 1;
}
