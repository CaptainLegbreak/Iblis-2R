#include "D2Assert.h"

struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2SeedStrc { unsigned nLowSeed, nHighSeed; };
struct D2MissileDataStrc { char pad00[0xE]; short nSkillLevel; char pad10[0xC]; unsigned dwMissileFlags; char pad20[0x10]; int nHitFlags; char pad34[0xC]; unsigned dwFlags40; };
struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    int dwUnitId;
    int mode;
    D2MissileDataStrc* pMissileData;    // 0x10
    char pad18[0x10];
    D2SeedStrc pSeed;                   // 0x28
    char pad30[0xB8];
    int nOwnerType;                     // 0xE8
    int nOwnerId;                       // 0xEC
    char padF0[0x38];
    unsigned secondaryFlags;            // 0x128
};
struct D2DamageStrc { unsigned dwHitFlags; unsigned short wResultFlags; };
struct Record_1400DD730
{
    char pad00[0x9C];
    int nChance;                        // 0x9C
    char padA0[0x14];
    unsigned dwHitChanceCalc;           // 0xB4
    char padB8[0x18];
    unsigned dwHitFlags;                // 0xD0
    unsigned short wResultFlags;        // 0xD4
};
struct D2PlayerRecordStrc;

Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
D2PlayerRecordStrc* sub_00000001402826C0(D2UnitStrc* pUnit);   // 0x00000001402826C0
int MISSILE_EvaluateMissileFormula(unsigned char version, D2UnitStrc* missile, D2UnitStrc* owner, unsigned calc, int id, int level);   // 0x00000001402C1B20
void sub_000000014032D7E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2PlayerRecordStrc* pRecord);   // 0x000000014032D7E0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nGUID);   // 0x00000001403772D0
void sub_000000014039E230(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x000000014039E230

static __forceinline unsigned MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? 0xFFFFFFFF : (unsigned)pUnit->dwClassId;
}

static __forceinline D2UnitStrc* UNITS_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return !(pUnit->secondaryFlags & 0x400) ? nullptr : sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

static __forceinline unsigned MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwMissileFlags;
}

static __forceinline void MISSILE_SetFlags(D2UnitStrc* pUnit, unsigned dwFlags)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->dwMissileFlags = dwFlags;
}

static __forceinline unsigned MISSILE_GetFlags40(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwFlags40;
}

static __forceinline int MISSILE_GetHitFlags(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissileDataStrc* pData = pUnit->pMissileData;
        if (pData)
        {
            int* pField = &pData->nHitFlags;
            if (pField)
                return *pField;
        }
    }
    return 0;
}

static __forceinline int MISSILE_GetLevel(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->nSkillLevel;
}

static __forceinline unsigned SEED_RollPercentage(D2SeedStrc* pSeed)
{
    unsigned long long nValue = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned)nValue;
    pSeed->nHighSeed = (unsigned)(nValue >> 32);
    return (unsigned)nValue % 100;
}

// 0x0000000140401010
void sub_0000000140401010(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage)
{
    Record_1400DD730* pRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pRecord)
        return;

    D2UnitStrc* pOwner = UNITS_GetOwner(pGame, pMissile);
    pDamage->dwHitFlags |= pRecord->dwHitFlags;
    pDamage->wResultFlags |= pRecord->wResultFlags;

    if (!(MISSILE_GetFlags(pMissile) & 4))
    {
        if (pOwner)
            sub_000000014039E230(pGame, 15, pOwner, pTarget, pDamage);
        MISSILE_SetFlags(pMissile, MISSILE_GetFlags(pMissile) | 4);
    }

    if (pRecord->nChance && !(MISSILE_GetFlags(pMissile) & 0x10) && !(MISSILE_GetFlags40(pMissile) & 0x40000))
    {
        if (pOwner && pOwner->dwUnitType == 0)
        {
            if (D2PlayerRecordStrc* pPlayerRecord = sub_00000001402826C0(pOwner))
            {
                sub_000000014032D7E0(pGame, pOwner, pPlayerRecord);
                MISSILE_SetFlags(pMissile, MISSILE_GetFlags(pMissile) | 0x10);
            }
        }
    }

    if (MISSILE_GetHitFlags(pMissile) & 4)
    {
        unsigned nCalc = pRecord->dwHitChanceCalc;
        int nChance = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, UNITS_GetOwner(pGame, pMissile), nCalc, MISSILE_GetClassId(pMissile), MISSILE_GetLevel(pMissile));
        if (nChance > 0 && (int)SEED_RollPercentage(&pMissile->pSeed) < nChance)
            pDamage->wResultFlags |= 0x40;
    }
}
