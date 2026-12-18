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

struct D2PropertiesTxt
{
    unsigned char pad0x000[0x30];
};

struct D2PropertiesVector
{
    D2PropertiesTxt* pData;
    Size nSize;

    __forceinline const D2PropertiesTxt& operator[](Size n) const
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
    unsigned char pad0x0000[0x240];
    D2PropertiesVector magicPropCodeTbl;                   // +0x240
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

struct D2PropertyCodeStrc { short nIndex; unsigned short nType; };
// 0x00000001403D3210
const D2PropertiesTxt* DATATBLS_GetPropertyCodeRecord(unsigned char nDataFlag, D2PropertyCodeStrc tCode)
{
    if (tCode.nType)
        return nullptr;
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataFlag);
    const int idx = tCode.nIndex;
    if (!(idx >= 0 && size_t(idx) < dataTable->magicPropCodeTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1658 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: idx >= 0 && size_t(idx) < dataTable->magicPropCodeTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (idx >= 0 && size_t(idx) < dataTable->magicPropCodeTbl.size())
        return &dataTable->magicPropCodeTbl[size_t(idx)];

    return nullptr;
}


