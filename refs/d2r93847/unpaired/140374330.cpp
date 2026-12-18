struct D2ItemsTxt
{
    unsigned char pad0000[0xE4];
    unsigned int dwItemFlags;
};
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368E50
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140374330
unsigned int ITEMS_GetWeaponRackFlag(unsigned char nDataSet, unsigned int nItemId)
{
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
    }
    return pItem->dwItemFlags & 2;
}
