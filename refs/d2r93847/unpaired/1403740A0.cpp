struct D2UnitStrc;
struct D2ItemDataStrc
{
    unsigned char pad0000[0x18];
    unsigned int dwFlags;
};
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500
bool AssertItemUnit(const bool* pResult, ...); // 0x0000000140367740
bool AssertItemData(const bool* pResult, ...); // 0x0000000140369EB0
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403740A0
int ITEMS_IsEthereal(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
        return 0;
    const auto* pData = ITEMS_GetItemData(pUnit);
    if (!pData)
    {
        const bool bValid = pData != nullptr;
        if (AssertItemData(&bValid))
            __debugbreak();
        return 0;
    }
    return pData->dwFlags & 0x400000;
}
