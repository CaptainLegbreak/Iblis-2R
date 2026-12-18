struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0xC8];
    unsigned int nTypeCode;
};
struct ItemTypeCodeEntry
{
    unsigned int nCode;
    unsigned short nType;
    unsigned short pad0006;
};
extern ItemTypeCodeEntry gItemTypeByCode[]; // 0x000000014237AD90
extern unsigned int gnItemTypeCodeCount; // 0x000000014237ADD0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140369A60
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403731F0
unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* pUnit)
{
#line 4988 "D2Common\\src\\Items\\Items.cpp"
    const int nClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nDataSet = UNITS_GetDataSet(pUnit);
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nClass);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
    }
    const unsigned int nCount = gnItemTypeCodeCount;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        if (pItem->nTypeCode == gItemTypeByCode[i].nCode)
            return gItemTypeByCode[i].nType;
    }
    return 0;
}
