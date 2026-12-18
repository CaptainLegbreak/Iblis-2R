struct D2ItemsTxt
{
    unsigned char pad0000[0x12E];
    short nPrimaryType;
    short nSecondaryType;
};
struct D2ItemTypeBits
{
    const unsigned int* pWords;
    unsigned long long nWords;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1350];
    unsigned long long nItemTypes;
    unsigned char pad1358[8];
    int nWordsPerItemType;
    unsigned int pad1364;
    D2ItemTypeBits tEquivalence;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
const D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataSet, unsigned int nItemId); // 0x0000000140314110
int DATATBLS_GetItemTypesCount(unsigned char nDataSet); // 0x000000014036A6F0
const unsigned int* GetItemTypeWord(const D2ItemTypeBits* pBits, unsigned long long nIndex); // 0x0000000140367220
extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0
bool AssertNarrowCount(const bool* pResult, ...); // 0x0000000140086960
bool AssertTargetType(const bool* pResult, ...); // 0x0000000140368CA0
bool AssertItemsRow(const bool* pResult, ...); // 0x0000000140368AF0
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368C40
bool AssertPrimaryType(const bool* pResult, ...); // 0x0000000140369CD0
void __debugbreak();
#pragma intrinsic(__debugbreak)
static __forceinline int GetTypesCount(unsigned char nDataSet)
{
    const auto nCount = DATATBLS_GetDataTables(nDataSet)->nItemTypes;
    const int nNarrowed = static_cast<int>(nCount);
    if (static_cast<unsigned long long>(nNarrowed) != nCount || nNarrowed < 0)
    {
        const bool bValid = false;
        if (AssertNarrowCount(&bValid))
            __debugbreak();
    }
    return nNarrowed;
}

// 0x0000000140373A60
int ITEMS_CheckItemTypeIdByItemId(unsigned char nDataSet, unsigned int nItemId, int nTargetType)
{
    if (nTargetType < 0 || nTargetType >= GetTypesCount(nDataSet))
    {
        const bool bValid = false;
        if (AssertTargetType(&bValid))
            __debugbreak();
    }
    if (nTargetType < 0 || nTargetType >= GetTypesCount(nDataSet))
        return 0;
    const auto* pItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (!pItem)
    {
        const bool bValid = pItem != nullptr;
        if (AssertItemsRow(&bValid))
            __debugbreak();
        return 0;
    }
    const auto* pPrimaryItem = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    int nPrimaryType;
    if (!pPrimaryItem)
    {
        const bool bValid = pPrimaryItem != nullptr;
        if (AssertItemRecord(&bValid))
            __debugbreak();
        nPrimaryType = -1;
    }
    else
        nPrimaryType = pPrimaryItem->nPrimaryType;
    if (nPrimaryType < 0 || nPrimaryType >= DATATBLS_GetItemTypesCount(nDataSet))
    {
        const bool bValid = false;
        if (AssertPrimaryType(&bValid))
            __debugbreak();
    }
    if (nPrimaryType < 0 || nPrimaryType >= DATATBLS_GetItemTypesCount(nDataSet))
        return 0;
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const auto* pPrimaryBits = GetItemTypeWord(&pTables->tEquivalence, nPrimaryType * pTables->nWordsPerItemType);
    const auto nBit = static_cast<unsigned long long>(nTargetType);
    if (pPrimaryBits[nBit >> 5] & gdwBitMasks[nBit & 31])
        return 1;
    const int nSecondaryType = pItem->nSecondaryType;
    if (nSecondaryType == 0 || nSecondaryType >= DATATBLS_GetItemTypesCount(nDataSet))
        return 0;
    const auto* pSecondaryBits = GetItemTypeWord(&pTables->tEquivalence, nSecondaryType * pTables->nWordsPerItemType);
    return pSecondaryBits[nBit >> 5] & gdwBitMasks[nBit & 31];
}
