#include "D2Assert.h"
struct D2PropertyStrc { int nProperty, nLayer, nMin, nMax; };
struct D2GemPropertyListsStrc
{
    unsigned char pad0000[0x30];
    D2PropertyStrc tWeapon[3];
    D2PropertyStrc tHelm[3];
    D2PropertyStrc tShield[3];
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
// 0x00000001403D5310
const D2PropertyStrc* ITEMMODS_GetGemProperty(const D2GemPropertyListsStrc* pLists, int nMod, unsigned int nType)
{
    const D2PropertyStrc* apProperties[3] = {pLists->tWeapon, pLists->tHelm, pLists->tShield};
#line 141 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(nType < 3, "BC_ASSERT: nType < nNumGemProperties");
#line 142 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_BC_ASSERT(static_cast<unsigned int>(nMod) < 3, "BC_ASSERT: nMod < MAX_GEMITEM_PROPERTIES && nMod >= 0");
    return &apProperties[nType][static_cast<unsigned int>(nMod)];
}

