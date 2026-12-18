#include "D2Assert.h"
struct D2DetailedAssertSite { const char* szFile; int nLine; const char* szExpression; const char* szTitle; const char* szDetails; };
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite); // 0x0000000140075FF0
struct D2ItemsTxt
{
    unsigned char pad0x000[0x80];
    unsigned int dwCode, dwNormCode, dwUberCode, dwEliteCode;
};
// Base item tier; field names follow D2MOO ItemsTbls.h.
static __forceinline int ClassifyBaseTier(D2ItemsTxt* p)
{
    int nTier = 0;
    if (p)
    {
        const unsigned int nCode = p->dwCode;
        if (nCode == p->dwUberCode)
            return 1;
        if (nCode == p->dwEliteCode)
            nTier = 2;
    }
    return nTier;
}
// 0x0000000140371D80
int sub_0000000140371D80(D2ItemsTxt* pItemsTxtRecord)
{
    if (reinterpret_cast<unsigned long long>(pItemsTxtRecord) == 0)
    {
        if ([](...) -> bool
        {
#line 2314 "D2Common\\src\\Items\\Items.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: ptItemStats" };
            return D2_ReportDetailedAssert(&site);
        }())
        {
            __debugbreak();
            return 0;
        }
    }
    return ClassifyBaseTier(pItemsTxtRecord);
}
