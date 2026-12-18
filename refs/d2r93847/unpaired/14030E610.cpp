// Based on Iblis-Codex DATATBLS_GetPlayerClassDebugName (Source/D2Common/DATATBLS/DataTbls.cpp), with the D2R
// sibling DATATBLS_GetObjectDebugName (queue/matched/14030E590). D2R reads the player class record through the
// inline CmnAccess.h getter: the data-table set from blz::array<.., 4>, then plrDataTbl, a blz::vector.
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

struct D2CharStatsTxt
{
    unsigned char pad0x00[0x20];
    char szClassName[0xB0];                          // +0x20
};

struct D2CharStatsVector
{
    D2CharStatsTxt* pData;
    Size nSize;

    __forceinline D2CharStatsTxt& operator[](Size n)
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
    unsigned char pad0x00[0x1240];
    D2CharStatsVector plrDataTbl;                    // +0x1240
};

struct D2DataTablesSlot
{
    D2DataTables* pDataTables;
    void* pReserved;
};

struct D2DataTablesArray
{
    D2DataTablesSlot tSlots[4];

    __forceinline D2DataTablesSlot& operator[](Size n)
    {
        if (!(n < 4))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 4;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return tSlots[n];
    }
};

extern D2DataTablesArray g_0000000142A9A580;   // 0x0000000142A9A580

void sub_0000000141227A80(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount);   // 0x0000000141227A80
int sub_0000000140080DA0(char* szDest, unsigned long long nCount, const char* szFormat, ...);   // 0x0000000140080DA0

__forceinline const D2CharStatsTxt* DATATBLS_GetCharStatsTxtRecord(unsigned char nDataFlag, int nClass)
{
    D2DataTables* dataTable = g_0000000142A9A580[nDataFlag].pDataTables;
    if (!(nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size()))
    {
        if ([](...) -> bool
        {
#line 1586 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size())
        return &dataTable->plrDataTbl[size_t(nClass)];

    return nullptr;
}

// 0x000000014030E610
void DATATBLS_GetPlayerClassDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nClass)
{
    if (nLength <= 0)
        return;

    const D2CharStatsTxt* pRecord = DATATBLS_GetCharStatsTxtRecord(nDataFlag, nClass);
    if (pRecord && pRecord->szClassName[0])
    {
        sub_0000000141227A80(szBuffer, 32, pRecord->szClassName, nLength);
        return;
    }

    sub_0000000140080DA0(szBuffer, nLength, "player %d", nClass);
}
