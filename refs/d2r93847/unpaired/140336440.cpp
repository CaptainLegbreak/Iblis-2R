struct D2UnitStrc;
struct D2DataTablesStrc
{
    unsigned char pad0000[0x298];
    unsigned long long nStates;
};
const unsigned int* STATES_GetStatFlags(D2UnitStrc* pUnit); // 0x00000001402F6370
unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit); // 0x000000014034A0E0
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned int nDataSet); // 0x0000000140300A90
bool AssertNarrowCount(const unsigned char* pCheck, ...); // 0x0000000140086960
void __debugbreak();
#pragma intrinsic(__debugbreak)

static __forceinline int GetMaskWordCount(D2UnitStrc* pUnit)
{
    const auto* pTables = DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit));
    const auto nCount = (pTables->nStates + 31) >> 5;
    const int nWords = static_cast<int>(nCount);
    if (nWords != nCount || nWords < 0)
    {
        const unsigned char bValid = 0;
        if (AssertNarrowCount(&bValid))
            __debugbreak();
    }
    return nWords;
}

// 0x0000000140336440
int STATES_CheckStateMaskOnUnit(D2UnitStrc* pUnit, const unsigned int* pMask)
{
    const auto* pFlags = STATES_GetStatFlags(pUnit);
    if (pFlags)
    {
        for (int i = 0; i < GetMaskWordCount(pUnit); ++i)
        {
            if (pFlags[i] & pMask[i])
                return 1;
        }
    }
    return 0;
}
