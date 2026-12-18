// 0x0000000140113990  the row of the client NPC menu table (0x142A48830: blz vector of 0x48-byte rows, the NPC's
// class id first) for an NPC; -1 for no unit, 0 when the NPC has no row.
// mxl2012-d2r: "Client menu builder / NPC row index / click-send | 0x1147a0 / 0x113990 / 0x117510 | verified".
// iblis: std:c++17
#include "D2Assert.h"

struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2NpcMenuRowStrc
{
    short nNpcId;                                    // +0x00
    char _unk0x02[0x46];
};

struct D2NpcMenuTable
{
    D2NpcMenuRowStrc* pRows;
    Size nCount;

    __forceinline const D2NpcMenuRowStrc& operator[](Size n) const
    {
        if (n >= nCount)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nCount);
            }())
                __debugbreak();
        }
        return pRows[n];
    }
    Size size() const { return nCount; }
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
extern D2NpcMenuTable g_0000000142A48830;   // 0x0000000142A48830

// 0x0000000140113990
int sub_0000000140113990(D2UnitStrc* pNpc)
{
    if (!pNpc)
    {
        return -1;
    }

    const short nClassId = UNITS_GetUnitClassId(pNpc, "D2Client\\src\\UI\\npcmenu.cpp", 4310);
    for (int i = 0; i < (int)g_0000000142A48830.size(); ++i)
    {
        if (g_0000000142A48830[i].nNpcId == nClassId)
        {
            return i;
        }
    }

    return 0;
}
