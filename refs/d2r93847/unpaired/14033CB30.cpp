#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
using Size = unsigned long long;
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize); // 0x0000000140075BF0

struct D2ClassSkillCountVector
{
    const int* pData;
    Size nSize;
    __forceinline const int& operator[](Size idx) const
    {
        Size n = idx;
        if (idx >= nSize)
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
struct D2DataTables
{
    unsigned char pad0x00[0x11D0];
    D2ClassSkillCountVector nClassSkillCount;
};
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90

// Class skill count, analogous to D2MOO SKILLS_GetPlayerSkillCount.
// 0x000000014033CB30
int sub_000000014033CB30(unsigned char nDataSet, int nClass)
{
    if (!(nClass >= 0 && nClass < 8))
    {
        if ([](...) -> bool
        {
#line 4773 "D2Common\\src\\Skills\\Skills.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nClass >= 0 && nClass < DataTablesGetNumPlayerClass(ver)" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
    if (nClass >= 0 && nClass < 8)
    {
        const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
        return pTables->nClassSkillCount[static_cast<Size>(nClass)];
    }
    return 0;
}


