struct D2UnitStrc;
struct D2SeedStrc;
extern int g_0000000142A9BD90; // 0x0000000142A9BD90
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
bool sub_000000014036D4D0(D2UnitStrc*); // 0x000000014036D4D0
int ITEMS_CheckItemFlag(D2UnitStrc*, unsigned int, int, const char*); // 0x000000014036E2D0
D2SeedStrc* sub_000000014036CC80(D2UnitStrc*); // 0x000000014036CC80
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc*); // 0x000000014034A1E0
int sub_00000001401B9A60(D2SeedStrc*, int, int); // 0x00000001401B9A60
// 0x00000001403D5860
int ITEMMODS_RollPropertyValue(D2UnitStrc* pUnit, int nA, int nB)
{
    if (nA == nB)
        return nA;
    const int nMin = nA <= nB ? nA : nB;
    const int nMax = nA <= nB ? nB : nA;
    if (g_0000000142A9BD90)
    {
        if (nMax > 0)
            return nMax;
        return nMin;
    }
    D2SeedStrc* pSeed;
    if (UNITS_GetUnitType(pUnit) == 4)
    {
#line 2246 "D2Common\\src\\Items\\ItemMods.cpp"
        if (sub_000000014036D4D0(pUnit) && ITEMS_CheckItemFlag(pUnit, 0x10000000, __LINE__, __FILE__))
            return nMax;
        if (sub_000000014036D4D0(pUnit))
            return nMin;
        pSeed = sub_000000014036CC80(pUnit);
    }
    else
        pSeed = sub_000000014034A1E0(pUnit);
    return sub_00000001401B9A60(pSeed, nMin, nMax);
}
