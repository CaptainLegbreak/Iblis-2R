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
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet);   // 0x0000000140300A90
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int DATATBLS_GetItemTypesCount(unsigned char nDataSet); // 0x000000014036A6F0
const unsigned int* GetItemTypeWord(const D2ItemTypeBits* pBits, unsigned long long nIndex); // 0x0000000140367220
extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0
bool AssertNarrowCount(const bool* pResult, ...); // 0x0000000140086960
bool AssertItemRecord(const bool* pResult, ...); // 0x0000000140368C40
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

struct D2UnitStrc;
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
bool AssertItemUnitType(const bool* pResult, ...); // 0x0000000140367320

// 0x0000000140373890
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType)
{
    if (!pUnit)
        return 0;
    if (UNITS_GetUnitType(pUnit) != 4)
    {
        const bool bValid = false;
        if (AssertItemUnitType(&bValid))
            __debugbreak();
    }
    if (nTargetType < 0 || nTargetType >= GetTypesCount(UNITS_GetDataSet(pUnit)))
        return 0;
#line 4725 "D2Common\\src\\Items\\Items.cpp"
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
    const int nPrimaryType = pItem->nPrimaryType;
    if (nPrimaryType == -1)
        return 0;
    const auto* pTables = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit));
    const auto* pPrimaryBits = GetItemTypeWord(&pTables->tEquivalence, nPrimaryType * pTables->nWordsPerItemType);
    const auto nBit = static_cast<unsigned long long>(nTargetType);
    if (pPrimaryBits[nBit >> 5] & gdwBitMasks[nBit & 31])
        return 1;
#line 4739 "D2Common\\src\\Items\\Items.cpp"
    const int nSecondClass = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const auto nSecondDataSet = UNITS_GetDataSet(pUnit);
    const auto* pSecondItem = DATATBLS_GetItemsTxtRecord(nSecondDataSet, nSecondClass);
    if (!pSecondItem || pSecondItem->nSecondaryType <= 0)
        return 0;
    const int nSecondaryType = static_cast<const volatile short&>(pSecondItem->nSecondaryType);
    if (nSecondaryType >= DATATBLS_GetItemTypesCount(UNITS_GetDataSet(pUnit)))
        return 0;
    const auto* pSecondaryBits = GetItemTypeWord(&pTables->tEquivalence, nSecondaryType * pTables->nWordsPerItemType);
    return pSecondaryBits[nBit >> 5] & gdwBitMasks[nBit & 31];
}
