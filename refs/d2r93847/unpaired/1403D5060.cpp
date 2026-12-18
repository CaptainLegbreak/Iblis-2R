#include "D2Assert.h"

struct D2UnitStrc;
struct D2PropertyStrc
{
    short nProperty;
    short nPropertyHigh;
    int nLayer;
    int nMin;
    int nMax;
};

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using ItemModCallback = void (*)(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem,
    const D2PropertyStrc* ptProperty, int nCallbackArg, int nExtra, int nState, int nFlags, void* pContext);
struct D2ItemModCallStrc
{
    ItemModCallback pfnFunction;
    int nCallbackArg;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem); // 0x00000001403730D0
int sub_00000001403D32D0(unsigned char nDataSet); // 0x00000001403D32D0
void sub_00000001403D4620(int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const void* pMods, int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext); // 0x00000001403D4620
extern D2ItemModCallStrc sgtItemModCall[]; // 0x0000000142386BE0

#define D2_BC_ASSERT(expr, details) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", details }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

// 0x00000001403D5060
void sub_00000001403D5060(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem,
    const void* pMods, int nIndex, int nMode, int nExtra, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext)
{
    if (ITEMS_GetItemFormat(pItem) >= 1)
    {
        sub_00000001403D4620(nType, pUnit, pItem, pMods, nIndex, nMode, ptProperty, nState, nFlags, pContext);
        return;
    }

#line 1596 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(ptProperty, "BC_ASSERT: ptProperty");
    if (!ptProperty || ptProperty->nPropertyHigh)
        return;

    const int nModOffset = ptProperty->nProperty;
#line 1600 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(nModOffset >= 0 && nModOffset < sub_00000001403D32D0(nDataSet), "BC_ASSERT: nModOffset >= 0 && nModOffset < DataTablesGetNumMagicProperties(ver)");
    if (nModOffset < 0 || nModOffset >= sub_00000001403D32D0(nDataSet))
        return;

#line 1605 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(sgtItemModCall[nModOffset].pfnFunction, "BC_ASSERT: sgtItemModCall[nModOffset].pfnFunction");
    const ItemModCallback pfnFunction = sgtItemModCall[nModOffset].pfnFunction;
    if (pfnFunction)
        pfnFunction(nDataSet, nType, pUnit, pItem, ptProperty, sgtItemModCall[nModOffset].nCallbackArg, nExtra, nState, nFlags, pContext);
}
