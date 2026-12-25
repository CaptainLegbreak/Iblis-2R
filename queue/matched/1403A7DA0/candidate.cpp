struct D2UnitStrc { int dwUnitType, dwClassId; char pad8[0x1B5]; unsigned char nVersion; };
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2DamageStrc;
struct Damage;
struct Record_1400C5F30 { char pad00[0x9C]; int dwDmgParam[5]; };
struct Record_1400670E0 { char pad00[0x3D]; union { unsigned char nFlags; struct { unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1; }; }; };
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId); // 0x00000001400C5F30
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId); // 0x00000001400670E0
int MISSMODE_GetDamageValue(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage); // 0x0000000140398210
// iblis: differs this caller uses the damage it returns; the callers that drop it declare it void
void MISSMODE_AddDamageValue(D2GameStrc* pGame, D2UnitStrc* pMissile, void* pUnit, Damage* pDamage, int nDamage); // 0x0000000140398870

inline unsigned int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int MONSTERS_IsUndead(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, pUnit->dwClassId);
    return pRecord && (pRecord->nFlags & 8) || pRecord && (pRecord->nFlags & 0x10);
}

inline int MONSTERS_IsDemon(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nVersion, pUnit->dwClassId);
    return pRecord && pRecord->nFlags & 0x20;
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

// 0x00000001403A7DA0
void MISSMODE_SrvDmg05_BlessedHammer(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return;

    const int nBaseDamage = MISSMODE_GetDamageValue(pGame, pMissile, pUnit, pDamage);
    if (pMissilesTxtRecord->dwDmgParam[0] > 0 && MONSTERS_IsUndead(pUnit))
        MISSMODE_AddDamageValue(pGame, pMissile, pUnit, reinterpret_cast<Damage*>(pDamage), DATATBLS_ApplyRatio(nBaseDamage, pMissilesTxtRecord->dwDmgParam[0], 100));
    if (pMissilesTxtRecord->dwDmgParam[1] > 0 && MONSTERS_IsDemon(pUnit))
        MISSMODE_AddDamageValue(pGame, pMissile, pUnit, reinterpret_cast<Damage*>(pDamage), DATATBLS_ApplyRatio(nBaseDamage, pMissilesTxtRecord->dwDmgParam[1], 100));
}
