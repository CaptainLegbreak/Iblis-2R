struct D2UnitStrc;
struct D2PropertyStrc;
unsigned char UNITS_GetDataSet(const D2UnitStrc*); // 0x000000014034A0E0
void sub_00000001403D5060(unsigned char, int, int, D2UnitStrc*, const D2PropertyStrc*, int, int, int, const D2PropertyStrc*, int, int, void*); // 0x00000001403D5060
// 0x00000001403D3420
void ITEMMODS_AddPropertyToItem(D2UnitStrc* pItem, const D2PropertyStrc* pProperty)
{
    if (pItem)
        sub_00000001403D5060(UNITS_GetDataSet(pItem), 7, 0, pItem, pProperty, 0, 0, 0, pProperty, 0, 0x40, nullptr);
}
