struct D2UnitStrc;
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
void sub_00000001402F7940(D2UnitStrc*, int, int, unsigned short); // 0x00000001402F7940
// 0x00000001403CD3F0
int ITEMMODS_ClearItemDurability(unsigned char, int, D2UnitStrc*, D2UnitStrc* pItem, const void*, int, int, int, int, D2UnitStrc* pTarget)
{
    if (!pTarget || UNITS_GetUnitType(pTarget) != 4)
        pTarget = pItem;
    sub_00000001402F7940(pTarget, 0x49, 0, 0);
    sub_00000001402F7940(pTarget, 0x48, 0, 0);
    return 1;
}
