// The helpers defined inline have no call here: the link inlined them.

struct D2GameStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x1B5];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2DamageContextStrc_14034B580
{
    D2GameStrc* pGame;                      // 0x00
    void* unk0x08;
    D2UnitStrc* pAttacker;                  // 0x10
    D2UnitStrc* pDefender;                  // 0x18
    char unk0x20[0x10];
    int aFlatReduction[8];                  // 0x30
};
struct D2ResistTableEntryStrc_14034B580
{
    int* pDamage;                           // 0x00
    char unk0x08[0x18];
    int nReduction;                         // 0x20
};
struct Record_1400670E0
{
    char unk0x00[0x3C];
    signed char nFlags3C;                   // 0x3C
};
Record_1400670E0* sub_00000001400670E0(unsigned char tableIndex, int nId);   // 0x00000001400670E0
int sub_000000014034B3E0(D2DamageContextStrc_14034B580* pContext, D2ResistTableEntryStrc_14034B580* pEntry);   // 0x000000014034B3E0
int sub_000000014034B580(D2DamageContextStrc_14034B580* pContext, D2ResistTableEntryStrc_14034B580* pEntry, int nValue);   // 0x000000014034B580
void sub_000000014039F9A0(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int nDamage);   // 0x000000014039F9A0

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nMultiplier * nValue / nDivisor;
}

inline int MONSTERS_TestModeFlag80(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->tableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return (pRecord->nFlags3C & 0x80) != 0;
}

// One damage type after resistance, flat reduction and absorb.
// 0x000000014034B6C0
int SUNITDMG_ApplyResistance(D2DamageContextStrc_14034B580* pContext, D2ResistTableEntryStrc_14034B580* pEntry, int bIgnoreReduction)
{
    int* pDamage = pEntry->pDamage;
    int nDamage = *pDamage;
    if (nDamage <= 0)
    {
        *pDamage = 0;
        return 0;
    }
    int nResistance = sub_000000014034B3E0(pContext, pEntry);
    if (bIgnoreReduction)
    {
        if (nResistance > 0)
            nResistance = 0;
    }
    else
        nDamage -= pContext->aFlatReduction[pEntry->nReduction];
    if (nDamage > 0 && nResistance)
        nDamage = DATATBLS_ApplyRatio(nDamage, 100 - (nResistance < 100 ? nResistance : 100), 100);
    if (!bIgnoreReduction)
        nDamage = sub_000000014034B580(pContext, pEntry, nDamage);
    if (MONSTERS_TestModeFlag80(pContext->pDefender))
        sub_000000014039F9A0(pContext->pGame, pContext->pDefender, pContext->pAttacker, nDamage);
    *pDamage = nDamage;
    return nDamage;
}
