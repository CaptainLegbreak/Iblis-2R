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
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2SetItemsTxt
{
    unsigned char pad0x000[0x1CC];
};

struct D2SetItemsVector
{
    D2SetItemsTxt* pData;
    Size nSize;

    __forceinline const D2SetItemsTxt& operator[](Size n) const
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

    Size size() const { return nSize; }
};

struct D2DataTables
{
    unsigned char pad0x0000[0x13A8];
    D2SetItemsVector setItemsTbl;                   // +0x13A8
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

// 0x0000000140194270
const D2SetItemsTxt* DATATBLS_GetSetItemsTxtRecord(unsigned char nDataFlag, int nIndex)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataFlag);
    if (!(nIndex >= 0 && size_t(nIndex) < dataTable->setItemsTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1852 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nIndex >= 0 && size_t(nIndex) < dataTable->setItemsTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nIndex >= 0 && size_t(nIndex) < dataTable->setItemsTbl.size())
        return &dataTable->setItemsTbl[size_t(nIndex)];

    return nullptr;
}

