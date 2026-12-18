struct D2DataTablesStrc
{
    unsigned char pad0000[0xF60];
    unsigned long long nMonStats;
};
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
bool AssertNarrowCount(const bool* pResult, ...); // 0x0000000140086960
bool AssertMonsterId(const bool* pResult, ...); // 0x00000001403AE110
void __debugbreak();
#pragma intrinsic(__debugbreak)

static __forceinline int GetMonStatsCount(unsigned char nDataSet)
{
    const auto nCount = DATATBLS_GetDataTables(nDataSet)->nMonStats;
    const int nNarrowed = static_cast<int>(nCount);
    if (static_cast<unsigned long long>(nNarrowed) != nCount || nNarrowed < 0)
    {
        const bool bValid = false;
        if (AssertNarrowCount(&bValid))
            __debugbreak();
    }
    return nNarrowed;
}

// 0x00000001403AEA70
int MONSTERS_ValidateMonsterId(unsigned char nDataSet, short nMonsterId)
{
    if (nMonsterId < 0 || nMonsterId >= GetMonStatsCount(nDataSet))
    {
        const bool bValid = false;
        if (AssertMonsterId(&bValid))
            __debugbreak();
    }
    if (nMonsterId >= 0 && nMonsterId < GetMonStatsCount(nDataSet))
        return nMonsterId;
    return -1;
}
