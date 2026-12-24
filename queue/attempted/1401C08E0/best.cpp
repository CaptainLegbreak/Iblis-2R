struct D2UnitStrc;
int MISSILE_GetMinElemDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x0000000140293B60
int MISSILE_GetMaxElemDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x0000000140293CF0
struct Record_1400C5F30
{
    char pad000[0x10C];
    unsigned char nElemType;                // 0x10C
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
int sub_000000014024C400(D2UnitStrc* pUnit, int nElementType);   // 0x000000014024C400

// A percent of a value without overflow: the operands beyond 16 bits go through 64 bits or divide first.
__forceinline int ApplyPercent(long long nValue, long long nPercent)
{
    if (nValue > 0x100000)
    {
        if (((int)nValue & ~0xF) < 0x640)
            return (int)(nPercent * nValue / 100);
        return (int)nValue / 100 * (int)nPercent;
    }
    if (nPercent > 0x10000)
    {
        if (((int)nPercent & ~0xF) < 0x640)
            return (int)(nPercent * nValue / 100);
        return (int)nPercent / 100 * (int)nValue;
    }
    return (int)nPercent * (int)nValue / 100;
}

__forceinline void AddPercent(int* pValue, int nPercent)
{
    const int nValue = *pValue;
    *pValue = nValue + ApplyPercent(nValue, nPercent);
}

__forceinline int GetElemColor(Record_1400C5F30* pRecord)
{
    if (!pRecord)
        return 0;
    switch (pRecord->nElemType)
    {
    case 1:
        return 1;
    case 2:
        return 9;
    case 3:
    case 4:
        return 3;
    case 5:
        return 2;
    default:
        return 0;
    }
}

// Skill description: a missile's elemental damage range with the unit's elemental mastery added, its colour, and the frame scaling.
// 0x00000001401C08E0
void sub_00000001401C08E0(unsigned char nVersion, D2UnitStrc* pUnit, int nMissileId, int nLevel, int nMultiplier, int nDivisor,
                          int* pMin, int* pMax, int* pColor)
{
    *pMin = MISSILE_GetMinElemDamage(nVersion, nullptr, pUnit, nMissileId, nLevel);
    *pMax = MISSILE_GetMaxElemDamage(nVersion, nullptr, pUnit, nMissileId, nLevel);
    Record_1400C5F30* pRecord = sub_00000001400C5F30(nVersion, nMissileId);
    if (pRecord && pUnit)
    {
        AddPercent(pMin, sub_000000014024C400(pUnit, pRecord->nElemType));
        AddPercent(pMax, sub_000000014024C400(pUnit, pRecord->nElemType));
    }
    *pColor = GetElemColor(pRecord);
    *pMin = *pMin * nMultiplier / nDivisor >> 8;
    *pMax = *pMax * nMultiplier / nDivisor >> 8;
}
