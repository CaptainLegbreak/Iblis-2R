struct D2ItemsTxt
{
    unsigned char pad0000[0xE4];
    unsigned int dwStockFlags;
};
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368550
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403742F0
unsigned int ITEMS_AllowsMagicVendorStock(unsigned char nDataSet, unsigned int nItemId)
{
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
    }
    return pItem->dwStockFlags & 1;
}
