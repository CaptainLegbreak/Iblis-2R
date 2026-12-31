struct D2UnitStrc { int dwUnitType, dwClassId; char pad8[0xE0]; int dwOwnerType, dwOwnerId; char padF0[0x38]; unsigned dwFlagEx; };
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    char pad06[0x12];
    int dwPhysDamage, dwEnDmgPct, dwFireDamage, dwBurnDamage, dwBurnLen, dwLtngDamage, dwMagDamage, dwColdDamage, dwPoisDamage, dwPoisLen;
    char pad40[0xD8];
    int dwColdLen, dwFrzLen, dwLifeLeech, dwManaLeech, dwStamLeech, dwStunLen;
};
struct Record_1400C5F30 { char pad00[0xB4]; unsigned dwDmgCalc; char padB8[0x54]; unsigned char nElemType; };
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId); // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId); // 0x000000014032BC80
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel); // 0x000000014028D750
void MISSMODE_AddDamageValue(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nDamage); // 0x0000000140398870
// iblis: differs the types this unit names for the same objects

inline unsigned int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->dwFlagEx & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->dwOwnerType, pUnit->dwOwnerId);
}

inline int DATATBLS_ApplyRatio(int nValue, const int& nMultiplier, const int& nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }
    return nValue * nMultiplier / nDivisor;
}

inline int MISSMODE_Percentage(D2GameStrc* pGame, D2UnitStrc* pMissile, unsigned int nCalc)
{
    return MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, SUNIT_GetOwner(pGame, pMissile), nCalc, -1, -1);
}

inline int D2_Min(const int& a, const int& b) { return a < b ? a : b; }

// 0x00000001403A76F0
void MISSMODE_SrvDmg01_FireArrow_MagicArrow_ColdArrow(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return;

    const unsigned int nCalc = pMissilesTxtRecord->dwDmgCalc;
    int nPercentage = MISSILE_EvaluateMissileFormula(pGame->nVersion, pMissile, SUNIT_GetOwner(pGame, pMissile), nCalc, -1, -1);
    if (nPercentage <= 0)
        return;

    nPercentage = nPercentage < 100 ? nPercentage : 100;
    int nBonus = pDamage->dwPhysDamage;
    nBonus = DATATBLS_ApplyRatio(nBonus, nPercentage, 100);
    nBonus = D2_Min(nBonus, pDamage->dwPhysDamage);
    pDamage->dwPhysDamage -= nBonus;
    // the third argument is never read, so what the original passed isn't known
    MISSMODE_AddDamageValue(pGame, pMissile, nullptr, pDamage, nBonus);
}
