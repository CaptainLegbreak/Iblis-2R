// 0x00000001402D9730  D2Common\include\D2Common\CmnAccess.h (inlined in mods.cpp)
// The itemstatcost.txt record of a stat: CmnAccess.h's getter (line 1609) with the data tables from the data set,
// then statsTbl, a blz::vector of 0x144-byte records. Same shape as DATATBLS_GetCharStatsTxtRecord in
// queue/matched/14030E610.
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

struct D2ItemStatCostTxt
{
    unsigned char pad0x000[0x144];
};

struct D2ItemStatCostVector
{
    D2ItemStatCostTxt* pData;
    Size nSize;

    __forceinline const D2ItemStatCostTxt& operator[](Size n) const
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

struct D2DataTablesStrc
{
    unsigned char pad0x0000[0x1258];
    D2ItemStatCostVector statsTbl;                   // +0x1258
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)

// 0x00000001402D9730
const D2ItemStatCostTxt* DATATBLS_GetItemStatCostTxtRecord(unsigned char nDataFlag, int nStat)
{
    const D2DataTablesStrc* dataTable = DATATBLS_GetDataTables(nDataFlag);
    if (!(nStat >= 0 && size_t(nStat) < dataTable->statsTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1609 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nStat >= 0 && size_t(nStat) < dataTable->statsTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nStat >= 0 && size_t(nStat) < dataTable->statsTbl.size())
        return &dataTable->statsTbl[size_t(nStat)];

    return nullptr;
}
