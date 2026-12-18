struct D2ItemsTxt
{
    unsigned char pad0000[0x12E];
    short nPrimaryType;
};
struct D2ItemTypesTxt
{
    unsigned char pad0000[0x20];
    unsigned char nClass;
};
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
const D2ItemTypesTxt* DATATBLS_GetItemTypesTxtRecord(unsigned char nDataSet, int nType); // 0x000000014036A4B0
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368C40
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x0000000140374040
int ITEMS_IsClassSpecificByItemId(unsigned char nDataSet, unsigned int nItemId)
{
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    int nType;
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
        nType = -1;
    }
    else
        nType = pItem->nPrimaryType;

    const auto* pType = DATATBLS_GetItemTypesTxtRecord(nDataSet, nType);
    if (!pType)
        return 0;
    return pType->nClass < 8;
}
