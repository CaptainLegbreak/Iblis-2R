// 0x000000014151E990  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter). The entry's option by index, from its blz::vector of 0x58-byte options (+0x48).
#include "D2Assert.h"

bool D2_ReportSizeComparison(D2AssertSite* pSite, const unsigned long long& nValue, const unsigned long long& nSize);   // 0x0000000140075BF0

struct LootFilterOption
{
    char _unk0x00[0x58];
};

// blz::vector<LootFilterOption>, as much of it as this needs
struct LootFilterOptionVector
{
    LootFilterOption* pData;                           // +0x00
    unsigned long long nSize;                          // +0x08

    unsigned long long size() const
    {
        return nSize;
    }

    LootFilterOption& operator[](unsigned long long n)
    {
        if (!(n < nSize))
        {
            if ([&](...) -> bool
                {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                    static D2AssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed" };
                    return D2_ReportSizeComparison(&site, n, nSize);
                }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct LootFilterRuleDetailsListEntry
{
    char _unk0x00[0x48];
    LootFilterOptionVector tOptions;                   // +0x48
};

// 0x000000014151E990
LootFilterOption& sub_000000014151E990_GetOption(LootFilterRuleDetailsListEntry* pEntry, unsigned short nIndex)
{
#line 335 "D2Client\\src\\UI\\Widgets\\LootFilterRuleDetailsListEntry.cpp"
    D2_ASSERT(nIndex < pEntry->tOptions.size());
    return pEntry->tOptions[nIndex];
}
