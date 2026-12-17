struct D2DataTablesStrc
{
    unsigned char pad0000[0x1350];
    unsigned long long nItemTypes;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
bool AssertNarrowCount(const bool* pResult, ...); // 0x0000000140086960
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x000000014036A6F0
int DATATBLS_GetItemTypesCount(unsigned char nDataSet)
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


