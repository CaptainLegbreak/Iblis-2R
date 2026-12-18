#include "D2Assert.h"
using Size = unsigned long long;
struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportDetailedAssert(D2DetailedAssertSite*); // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*); // 0x0000000140075BF0
struct D2MonUModTxt { unsigned char pad0000[7]; unsigned char bTransferToMinion; unsigned char pad0008[0x18]; };
struct D2MonUModVector
{
    D2MonUModTxt* pData;
    Size nSize;
    __forceinline const D2MonUModTxt& operator[](Size n) const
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
struct D2DataTables { unsigned char pad0[0x1448]; D2MonUModVector uniqueMonsterTbl; };
D2DataTables* DATATBLS_GetDataTables(unsigned char); // 0x0000000140300A90
// 0x00000001404983C0
const D2MonUModTxt* sub_00000001404983C0(unsigned char nDataSet, int nIndex)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nIndex >= 0 && static_cast<Size>(nIndex) < dataTable->uniqueMonsterTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1926 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nIndex >= 0 && size_t(nIndex) < dataTable->uniqueMonsterTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }
    if (static_cast<Size>(nIndex) >= dataTable->uniqueMonsterTbl.size())
        return nullptr;
    return &dataTable->uniqueMonsterTbl[static_cast<Size>(nIndex)];
}
