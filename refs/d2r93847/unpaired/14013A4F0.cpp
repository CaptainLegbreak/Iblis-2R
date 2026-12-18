// 0x000000014013A4F0
// D2R-only (pets): the PetType.txt record accessor, inlined from CmnAccess.h (line 1623) with the blz::vector index
// check, as the verified 0x1402B49F0-style accessors are written.
#include "D2Assert.h"

struct D2PetTypeTxt
{
    unsigned char pad0000[0xC8];
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const unsigned long long* pIndex, const unsigned long long* pSize); // 0x0000000140075BF0

template<class Row> struct BlzVector
{
    Row* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    unsigned long long nReserved;

    __forceinline unsigned long long size() const { return nSize; }

    __forceinline Row& operator[](unsigned long long n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2DataTablesStrc
{
    unsigned char pad0000[0x12D8];
    BlzVector<D2PetTypeTxt> tPetTypes;
};

D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs the callers pass the data set as a byte (movzx ecx), as the verified 0x1400975B0 declares it

// 0x000000014013A4F0
D2PetTypeTxt* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataSet, int nPetType)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nDataSet);
#line 1623 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nPetType >= 0 && static_cast<unsigned long long>(nPetType) < pTables->tPetTypes.size());
    if (nPetType < 0 || static_cast<unsigned long long>(nPetType) >= pTables->tPetTypes.size())
        return nullptr;
    return &pTables->tPetTypes[nPetType];
}
