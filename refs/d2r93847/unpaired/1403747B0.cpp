struct D2ItemsTxt
{
    unsigned char pad0000[0x80];
    unsigned int dwCode;
    unsigned int dwNormalCode;
    unsigned int dwExceptionalCode;
    unsigned int dwEliteCode;
    unsigned char pad0090[0x12E - 0x90];
    short nPrimaryType;
    unsigned char pad0130[0xA];
    unsigned char nQuest;
};
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int ITEMS_CheckItemTypeIdByItemId(unsigned char nDataSet, unsigned int nItemId, int nType); // 0x0000000140373A60
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368C40
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403747B0
int ITEMS_GetQuestFromItemId(unsigned char nDataSet, unsigned int nItemId)
{
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (!ITEMS_CheckItemTypeIdByItemId(nDataSet, nItemId, 0x32) &&
        !ITEMS_CheckItemTypeIdByItemId(nDataSet, nItemId, 0x2D))
        return 0;
    if (pItem->dwExceptionalCode != pItem->dwCode && pItem->dwEliteCode != pItem->dwCode)
        return 0;

    const auto* pTypeItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (!pTypeItem)
    {
        const bool bValid = pTypeItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
    }
    else if (pTypeItem->nPrimaryType == 0x26)
        return 0;

    if (pItem->nQuest)
        return 0;
    return 1;
}
