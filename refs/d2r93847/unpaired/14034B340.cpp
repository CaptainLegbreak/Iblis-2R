// Units.cpp: the item type of the unit 0x14034B000 returns, or 0 when there is none.

struct D2UnitStrc;

D2UnitStrc* sub_000000014034B000(D2UnitStrc* pUnit);   // 0x000000014034B000
unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pUnit);   // 0x00000001403731F0

// 0x000000014034B340
int sub_000000014034B340(D2UnitStrc* pUnit)
{
    D2UnitStrc* pItem = sub_000000014034B000(pUnit);
    if (pItem)
    {
        return ITEMS_GetTypeFromCode(pItem);
    }

    return 0;
}
