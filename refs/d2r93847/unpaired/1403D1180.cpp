// Skill-tab property (+N to a class's skill tab). From Iblis-Codex's ITEMMODS_PropertyFunc10 (ItemMods.cpp); D2R
// checks the tab against eight classes (DataTablesGetNumPlayerClass(ver) * NUM_SKILLTABS = 24) before it packs it.
struct D2UnitStrc;
struct D2PropertyStrc { int nCode; int nLayer; int nMin; int nMax; };

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

#define D2_BC_ASSERT(expr, details) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", details }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

int ITEMMODS_RollPropertyValue(D2UnitStrc*, int, int); // 0x00000001403D5860
int sub_00000001403D5940(unsigned char, int, D2UnitStrc*, D2UnitStrc*, const D2PropertyStrc*, int, short, unsigned short, int, int, int, void*); // 0x00000001403D5940

// 0x00000001403D1180
int sub_00000001403D1180(unsigned char nDataSet, int nOp, D2UnitStrc* pOwner, D2UnitStrc* pItem, const D2PropertyStrc* ptProperty, int bSet, short nStat, const D2PropertyStrc*, int nValue, int nState, int nFlags, void* pContext)
{
    if (!ptProperty)
    {
#line 2827 "D2Common\\src\\Items\\ItemMods.cpp"
        D2_BC_ASSERT(ptProperty, "BC_ASSERT: ptProperty");
        return 0;
    }

    int nMin = nValue;
    if (!nMin)
    {
        nMin = ITEMMODS_RollPropertyValue(pItem, ptProperty->nMin, ptProperty->nMax);
        if (!nMin)
        {
            return 0;
        }
    }

#line 2844 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(ptProperty->nLayer >= 0 && ptProperty->nLayer < 8 * 3, "BC_ASSERT: nTab >= 0 && nTab < DataTablesGetNumPlayerClass(ver) * NUM_SKILLTABS");
    const unsigned short nSkillLayer = static_cast<unsigned short>(ptProperty->nLayer % 3 + 8 * (ptProperty->nLayer / 3));
    return sub_00000001403D5940(nDataSet, nOp, pOwner, pItem, ptProperty, bSet, nStat, nSkillLayer, nMin, nState, nFlags, pContext);
}
