struct D2UnitStrc;
int MISSILE_GetMinElemDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x00000001402DB8F0
int MISSILE_GetMaxElemDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x00000001402DBA80
struct Record_1400DD730
{
    char pad000[0x10C];
    unsigned char nElemType;                // 0x10C
};
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int sub_00000001402933C0(D2UnitStrc* pUnit, int nElementType);   // 0x00000001402933C0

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

__forceinline int GetElemColor(Record_1400DD730* pRecord)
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
// 0x00000001402036C0
void sub_00000001402036C0(unsigned char nVersion, D2UnitStrc* pUnit, int nMissileId, int nLevel, int nMultiplier, int nDivisor,
                          int* pMin, int* pMax, int* pColor)
{
    *pMin = MISSILE_GetMinElemDamage(nVersion, nullptr, pUnit, nMissileId, nLevel);
    *pMax = MISSILE_GetMaxElemDamage(nVersion, nullptr, pUnit, nMissileId, nLevel);
    Record_1400DD730* pRecord = sub_00000001400DD730(nVersion, nMissileId);
    if (pRecord && pUnit)
    {
        AddPercent(pMin, sub_00000001402933C0(pUnit, pRecord->nElemType));
        AddPercent(pMax, sub_00000001402933C0(pUnit, pRecord->nElemType));
    }
    *pColor = GetElemColor(pRecord);
    *pMin = *pMin * nMultiplier / nDivisor >> 8;
    *pMax = *pMax * nMultiplier / nDivisor >> 8;
}
