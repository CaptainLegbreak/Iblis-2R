#include "D2Assert.h"

struct D2UnitStrc;
struct D2PropertyStrc
{
    union
    {
        struct { short nProperty; short nPropertyHigh; };
        int nPropertyCode;
    };
    int nLayer;
    int nMin;
    int nMax;
};
struct D2PropertiesTxt
{
    short nCode;
    unsigned char nSet[7];
    unsigned char pad0009;
    unsigned short wVal[7];
    unsigned char nFunc[7];
    unsigned char pad001F;
    unsigned short wStat[7];
    short nType;
};
struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
#define D2_BC_ASSERT(expr, details) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", details }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit); // 0x000000014034A0E0
const D2PropertiesTxt* DATATBLS_GetPropertiesTxtRecord(unsigned char nDataFlag, int nProperty); // 0x00000001403D3210
void sub_00000001403D4DB0(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods, int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext); // 0x00000001403D4DB0

using PropertyApplyFn = int (*)(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem,
    const D2PropertyStrc* ptProperty, int nSet, unsigned short wStat, unsigned short wVal, int nPrevious,
    int nState, int nFlags, void* pContext);
extern PropertyApplyFn g_0000000142386AB0[]; // 0x0000000142386AB0
extern int g_0000000142386BD8; // 0x0000000142386BD8

static __forceinline void ApplyProperty(unsigned char ver, int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem,
    const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext)
{
#line 3694 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(ver != 0, "BC_ASSERT: ver != GameVersion::Invalid");
    const D2PropertiesTxt* pPropTxt = DATATBLS_GetPropertiesTxtRecord(ver, ptProperty->nPropertyCode);
    if (!pPropTxt)
        return;
    int nPrevious = 0;
    for (long long i = 0; i < 7; ++i)
    {
        const unsigned char nFunction = pPropTxt->nFunc[i];
        if (nFunction >= g_0000000142386BD8)
            break;
        const PropertyApplyFn pfn = g_0000000142386AB0[nFunction];
        if (!pfn)
            break;
        const int nResult = pfn(ver, nType, pUnit, hItem, ptProperty, pPropTxt->nSet[i], pPropTxt->wStat[i],
            pPropTxt->wVal[i], nPrevious, nState, nFlags, pContext);
        if (i == 0)
            nPrevious = nResult;
    }
}

// 0x00000001403D4620
void sub_00000001403D4620(int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods,
    int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext)
{
#line 4079 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(ptProperty, "BC_ASSERT: ptProperty");
    if (!ptProperty || ptProperty->nProperty < 0)
        return;
#line 4086 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(hItem != nullptr, "BC_ASSERT: hItem != nullptr");
    const unsigned char ver = UNITS_GetDataSet(hItem);
    if (ptProperty->nPropertyHigh == 0)
    {
        ApplyProperty(ver, nType, pUnit, hItem, ptProperty, nState, nFlags, pContext);
    }
    else if (ptProperty->nPropertyHigh == 1)
    {
        sub_00000001403D4DB0(ver, nType, pUnit, hItem, pMods, nIndex, nMode, ptProperty, nState, nFlags, pContext);
    }
}
