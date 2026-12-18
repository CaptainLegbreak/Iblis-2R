struct D2ItemsTxt
{
    unsigned char pad0000[0x12E];
    short nPrimaryType;
};
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368C40
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140372D30
int ITEMS_GetItemTypeFromItemId(unsigned char nDataSet, unsigned int nItemId)
{
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
        return -1;
    }
    return pItem->nPrimaryType;
}
