// Adapted from Iblis-Codex MISSILE_AddSetStatePropText (1.14d) and D2MOO (MIT): for a set item, finds the set-bonus
// state the unit carries for the item's set and adds its property text. CmnAccess.h's checked set-items getter is
// inlined.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2UnitStrc;
struct D2StatListStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2SetItemsTxt
{
    char _unk0x000[0x30];
    short nSetId;                                    // +0x30
    char _unk0x032[0x19A];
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

struct D2DataTablesStrc
{
    unsigned char pad0x00[0x13A8];
    D2SetItemsVector setItems;                       // +0x13A8
};

struct D2SetPropTextResultStrc
{
    void* pValue;                                    // +0x00
    bool bHasValue;                                  // +0x08
};

extern const int gaSetPropIds[6];                // 0x0000000141CF58B8

int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pList, int nStatId, unsigned short nLayer); // 0x00000001402F5DF0
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90) takes the data flag as unsigned char; unsigned int makes callers zero-extend again
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int sub_000000014036CE70(D2UnitStrc* pItem);   // 0x000000014036CE70
int ITEMS_GetItemQuality(D2UnitStrc* pItem);   // 0x000000014036CF60
void sub_00000001402D9A3D_Unknown(D2UnitStrc* pUnit, void* pOut, int nArg2, int nArg3, int nState, int nArg5, int nArg6, int nArg7, void* pArg8, D2SetPropTextResultStrc* pResult);

__forceinline const D2SetItemsTxt* CMNACCESS_GetSetItemsTxtRecord(unsigned char nDataSet, int nIndex)
{
    const D2DataTablesStrc* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nIndex >= 0 && size_t(nIndex) < dataTable->setItems.size()))
    {
        if ([](...) -> bool
        {
#line 1852 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nIndex >= 0 && size_t(nIndex) < dataTable->setItemsTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nIndex >= 0 && size_t(nIndex) < dataTable->setItems.size())
    {
        const D2SetItemsVector& setItems = dataTable->setItems;
        return &setItems[nIndex];
    }

    return nullptr;
}

// 0x00000001402D98D0
void MISSILE_AddSetStatePropText(D2UnitStrc* pUnit, D2UnitStrc* pItem, void* pOut, int nArg2)
{
    if (ITEMS_GetItemQuality(pItem) != 5)
    {
        return;
    }

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SetItemsTxt* pSetItemsTxt = CMNACCESS_GetSetItemsTxtRecord(nDataSet, sub_000000014036CE70(pItem));
    if (!pSetItemsTxt)
    {
        return;
    }

    for (int i = 0; i < 6; ++i)
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, gaSetPropIds[i]);
        if (pStatList && pSetItemsTxt->nSetId == STATLIST_GetStatValue(nDataSet, pStatList, 71, 0))
        {
            D2SetPropTextResultStrc tResult;
            tResult.bHasValue = false;
            sub_00000001402D9A3D_Unknown(pUnit, pOut, nArg2, 0, gaSetPropIds[i], 0, 0, 1, nullptr, &tResult);
            return;
        }
    }
}
