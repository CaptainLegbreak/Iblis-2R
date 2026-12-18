struct D2DataTables
{
    unsigned char pad0000[0x248];
    unsigned long long nProperties;
};
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
bool AssertNarrowCount(const bool* pResult, ...); // 0x0000000140086960
void __debugbreak();
#pragma intrinsic(__debugbreak)

// 0x00000001403D32D0
int DATATBLS_GetMagicPropertiesCount(unsigned char nDataSet)
{
    const auto nCount = DATATBLS_GetDataTables(nDataSet)->nProperties;
    const int nNarrowed = static_cast<int>(nCount);
    if (static_cast<unsigned long long>(nNarrowed) != nCount || nNarrowed < 0)
    {
        const bool bValid = false;
        if (AssertNarrowCount(&bValid))
            __debugbreak();
    }
    return nNarrowed;
}



