struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0x12E];
    short nPrimaryType;
    unsigned char pad0130[0xA];
    unsigned char nQuest;
};
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemUnit(const bool* pResult, ...); // 0x0000000140367740
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140369B20
void __debugbreak();
#pragma intrinsic(__debugbreak)

struct D2ItemDataStrc
{
    unsigned char pad0000[0x18];
    unsigned int dwFlags;
};
D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem);   // 0x000000014034A500
bool AssertItemData(const bool* pResult, ...); // 0x0000000140369EB0

// 0x0000000140374370
int ITEMS_CanBeSold(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnit(&bValid))
            __debugbreak();
    }
    if (pUnit && UNITS_GetUnitType(pUnit) == 4)
    {
        const auto* pData = ITEMS_GetItemData(pUnit);
        if (!pData)
        {
            const bool bValid = pData != nullptr;
            if (AssertItemData(&bValid))
                __debugbreak();
        }
        else if (const unsigned int nFlags = pData->dwFlags & 0x1000)
            return nFlags == 0;
    }
#line 5076 "D2Common\\src\\Items\\Items.cpp"
    const int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nClass);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
        return 0;
    }
    if (pItem->nQuest >= 1)
        return 0;
    if (pItem->nPrimaryType == 0x27)
        return 0;
    return 1;
}
