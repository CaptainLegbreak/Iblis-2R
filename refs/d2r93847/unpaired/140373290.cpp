struct D2UnitStrc;
struct D2ItemsTxt
{
    unsigned char pad0000[0xC8];
    unsigned int dwWeapClass;
};
struct ItemTypeCodeEntry
{
    unsigned int nCode;
    unsigned short nType;
    unsigned short pad0006;
};
extern ItemTypeCodeEntry gItemTypeByCode[]; // 0x000000014237AD90
extern unsigned int gnItemTypeCodeCount; // 0x000000014237ADD0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140369A60
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140373290
unsigned short ITEMS_GetWeaponClassIdByItemId(unsigned char nDataSet, unsigned int nClass)
{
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
        if (pItem->dwWeapClass == gItemTypeByCode[i].nCode)
            return gItemTypeByCode[i].nType;
    }
    return 0;
}
