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
int DATATBLS_GetItemTypesCount(unsigned char nDataSet); // 0x000000014036A6F0
const unsigned int* GetItemTypeWord(const D2ItemTypeBits* pBits, unsigned long long nIndex); // 0x0000000140367220
extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0
bool AssertNarrowCount(const bool* pResult, ...); // 0x0000000140086960
bool AssertSourceType(const bool* pResult, ...); // 0x00000001403697F0
bool AssertTargetType(const bool* pResult, ...); // 0x000000014036A270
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

// 0x0000000140373C40
int ITEMS_CheckItemTypeEquivalence(unsigned char nDataSet, int nSourceType, int nTargetType)
{
    if (nSourceType < 0 || nSourceType >= GetTypesCount(nDataSet))
    {
        const bool bValid = false;
        if (AssertSourceType(&bValid))
            __debugbreak();
    }
    if (nSourceType < 0 || nSourceType >= GetTypesCount(nDataSet))
        return 0;
    if (nTargetType < 0 || nTargetType >= DATATBLS_GetItemTypesCount(nDataSet))
    {
        const bool bValid = false;
        if (AssertTargetType(&bValid))
            __debugbreak();
    }
    if (nTargetType < 0 || nTargetType >= DATATBLS_GetItemTypesCount(nDataSet))
        return 0;
    const auto* pTables = DATATBLS_GetDataTables(nDataSet);
    const auto* pBits = GetItemTypeWord(&pTables->tEquivalence, nSourceType * pTables->nWordsPerItemType);
    const auto nBit = static_cast<unsigned long long>(nTargetType);
    return pBits[nBit >> 5] & gdwBitMasks[nBit & 31];
}
