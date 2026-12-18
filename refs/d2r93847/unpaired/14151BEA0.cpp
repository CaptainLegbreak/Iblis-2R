// 0x000000014151BEA0  bc\sort.h
// D2R-only (loot filter sorting): bc::sort's checked comparison: a < b by the predicate (a function pointer and its
// context); when true, asserts !(b < a) ("Not a valid strict weak ordering", sort.h line 67).
#include "D2Assert.h"

bool D2_ReportAssertMessage(D2AssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50

#define D2_ASSERT_MSG(expr, msg) \
    do { if (!(expr)) { if ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, #msg, "Assertion Failed" }; \
        return D2_ReportAssertMessage(&site, msg); }()) __debugbreak(); } } while (0)

struct D2LootFilterEntryStrc;

struct D2LootFilterLessStrc
{
    bool (*pfnLess)(void* pContext, const D2LootFilterEntryStrc* pLeft, const D2LootFilterEntryStrc* pRight);   // +0x00
    void* pReserved;                                   // +0x08
    void* pContext;                                    // +0x10

    bool operator()(const D2LootFilterEntryStrc* pA, const D2LootFilterEntryStrc* pB) const
    {
        auto pfn = pfnLess;
        return pfn(pContext, pA, pB);
    }
};

// 0x000000014151BEA0
bool sub_000000014151BEA0(D2LootFilterLessStrc* pLess, const D2LootFilterEntryStrc* pLeft, const D2LootFilterEntryStrc* pRight)
{
    if ((*pLess)(pLeft, pRight))
    {
#line 67 "package_cache\\bc\\0.13.9\\include\\bc\\sort.h"
        D2_ASSERT_MSG(!(*pLess)(pRight, pLeft), "Not a valid strict weak ordering");
        return true;
    }
    return false;
}
