struct StatList;
struct D2UnitStrc { int dwUnitType; int dwClassId; char pad8[0x80]; StatList* pStatListEx; char pad90[0x12D]; unsigned char nVersion; };
struct D2GameStrc { char pad00[0x106]; unsigned char nVersion; };
struct D2DamageStrc { char pad00[0x118]; int dwColdLen, dwFrzLen; };
struct Record_1400DD730 { char pad00[0x9C]; int dwDmgParam[5]; };
struct Record_1400F94C0; struct StatRecord;
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId); // 0x00000001400DD730
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStat); // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nStat, StatRecord* pRecord); // 0x0000000140250F10

inline unsigned int MISSILE_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->pStatListEx;
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStat << 16) + nLayer, reinterpret_cast<StatRecord*>(pRecord));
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

inline int D2_Max(const int& a, const int& b) { return a < b ? b : a; }

// 0x0000000140400120
void MISSMODE_SrvDmg02_IceArrow_RoyalStrikeChaos(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit, D2DamageStrc* pDamage)
{
    Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, MISSILE_GetClassId(pMissile));
    if (!pMissilesTxtRecord)
        return;

    int nLength = STATLIST_UnitGetStatValue(pMissile, 56, 0);
    nLength = DATATBLS_ApplyRatio(nLength, D2_Max(pMissilesTxtRecord->dwDmgParam[0], 0), 100);
    pDamage->dwFrzLen = nLength;
    pDamage->dwColdLen = 0;
}
