struct D2UnitStrc;
struct D2SeedStrc;

extern int g_00000001423884E0[6]; // 0x00000001423884E0
extern int g_00000001423884F8; // 0x00000001423884F8
D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem); // 0x000000014036CC80
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax); // 0x0000000140153B00
void ITEMS_SetItemRow(D2UnitStrc* pItem, int nRow); // 0x000000014036DC80
int sub_0000000140367160(D2SeedStrc* pSeed, unsigned int nPowerOfTwoLimit); // 0x0000000140367160
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10

// 0x00000001403D3480
void ITEMMODS_RollItemRowAndValue(D2UnitStrc* pItem)
{
    const int nCount = g_00000001423884F8;
    D2SeedStrc* pSeed = ITEMS_GetItemSeed(pItem);
    const unsigned int nIndex = static_cast<unsigned int>(SEED_RollLimitedRandomNumber(pSeed, nCount));
    const int& nRow = g_00000001423884E0[nIndex];
    ITEMS_SetItemRow(pItem, nRow);

    int nValue;
    if (nRow == 9)
    {
        nValue = sub_0000000140367160(ITEMS_GetItemSeed(pItem), 4);
        ++nValue;
        nValue <<= 8;
    }
    else if (nRow == 7)
    {
        nValue = sub_0000000140367160(ITEMS_GetItemSeed(pItem), 4);
        ++nValue;
        nValue <<= 8;
    }
    else
        nValue = 1;
    STATLIST_SetUnitStat(pItem, 71, nValue, 0);
}
