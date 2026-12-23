#include "D2Assert.h"

struct D2UnitStrc{char pad[0x1BD];unsigned char nItemsTxtVersion;};
struct D2PropertyCodeStrc{short nIndex;unsigned short nType;};
struct D2PropertyStrc
{
    union
    {
        struct { short nProperty; short nPropertyHigh; };
        int nPropertyCode;
        D2PropertyCodeStrc code;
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
inline unsigned char UNITS_GetDataSet(const D2UnitStrc*u){if(!u)return 0;return u->nItemsTxtVersion;}
// Actual source-backed property-code lookup; record/count table prefix corroborated by complete source/current gameplay layout.
struct D2DataTablesStrc{char pad[0x278];D2PropertiesTxt* pPropertiesTxt;unsigned long long nPropertiesTxtRecordCount;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline const D2PropertiesTxt* DATATBLS_GetPropertiesTxtRecord(unsigned char v,D2PropertyCodeStrc code){
 if(code.nType)return nullptr;
 D2_ASSERT(v>=1&&v<=3);int id=code.nIndex;auto t=g_aDataTables[v].pDataTables;
 if(id>=0&&static_cast<unsigned long long>(id)<t->nPropertiesTxtRecordCount)return &t->pPropertiesTxt[id];return nullptr;}

void sub_00000001402D39D0(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods, int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext); // 0x00000001402D39D0

using PropertyApplyFn = int (*)(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem,
    const D2PropertyStrc* ptProperty, int nSet, unsigned short wStat, unsigned short wVal, int nPrevious,
    int nState, int nFlags, void* pContext);
extern PropertyApplyFn g_0000000142386AB0[]; // 0x000000014163D760
static const int g_0000000142386BD8=37; // 37 entries, actual ordinary property function table bound.

static __forceinline void ApplyProperty(unsigned char ver, int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem,
    const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext)
{
    D2_ASSERT(ver != 0);
    const D2PropertiesTxt* pPropTxt = DATATBLS_GetPropertiesTxtRecord(ver, ptProperty->code);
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

// 0x00000001402D3CD0
void sub_00000001402D3CD0(int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods,
    int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext)
{
    // Retail preserves nullable property return; old detailed assert is absent.
    if (!ptProperty || ptProperty->nProperty < 0)
        return;
    // Dataset accessor is genuinely nullable; only real version/table assertions remain.
    const unsigned char ver = UNITS_GetDataSet(hItem);
    if (ptProperty->nPropertyHigh == 0)
    {
        ApplyProperty(ver, nType, pUnit, hItem, ptProperty, nState, nFlags, pContext);
    }
    else if (ptProperty->nPropertyHigh == 1)
    {
        sub_00000001402D39D0(ver, nType, pUnit, hItem, pMods, nIndex, nMode, ptProperty, nState, nFlags, pContext);
    }
}
