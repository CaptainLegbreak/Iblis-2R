struct D2SuperUniquesTxt { unsigned char fields[0x3C]; };
struct D2SuperUniquesTable
{
    const D2SuperUniquesTxt* pRows;
    unsigned long long nCount;
};
struct D2DataTablesStrc
{
    unsigned char pad0000[0x1078];
    D2SuperUniquesTable tSuperUniques;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
void __debugbreak();
#pragma intrinsic(__debugbreak)
bool AssertNarrowCount(const unsigned char* pState, ...); // 0x0000000140086960

// 0x00000001403971E0
int DATATBLS_GetSuperUniquesTxtRecordCount(unsigned int nDataSet)
{
    const auto nCount = DATATBLS_GetDataTables(nDataSet)->tSuperUniques.nCount;
    const int nResult = static_cast<int>(nCount);
    if (nResult != nCount || nResult < 0)
    {
        const unsigned char nState = 0;
        if (AssertNarrowCount(&nState))
            __debugbreak();
    }
    return nResult;
}
