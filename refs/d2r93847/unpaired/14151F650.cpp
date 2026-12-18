// 0x000000014151F650  D2Client\src\UI\Widgets\LootFilterRuleDetailsListEntry.cpp
// D2R-only (loot filter). A subcategory entry refreshes its checkbox from its child options (0x58-byte entries at
// +0x48): options of kind 3 and options the rule refuses (0x1401BFDA0, when the value is scaled and the rule has a
// condition) are skipped; the first counted option's state is taken, and any option that differs makes it mixed (2).
// A new state goes to virtual slot 2. Logs when the entry is not set up or has no children.
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const unsigned long long* pValue, const unsigned long long* pSize);   // 0x0000000140075BF0
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

struct LootFilterRule
{
    char _unk0x00[0xA8];
    void* pCondition;                                  // +0xA8
};

bool sub_00000001401BFDA0_SetValue(LootFilterRule* pRule, int nValue);   // 0x00000001401BFDA0

struct LootFilterValueRecord
{
    unsigned char nKind;                               // +0x00
    char _unk0x01[0x1];
    char szName[8];                                    // +0x02
    unsigned char bScaled;                             // +0x0A
};

class LootFilterOption
{
public:
    virtual void Fn00(); virtual void Fn08(); virtual void Fn10(); virtual void Fn18();
    virtual void Fn20(); virtual void Fn28(); virtual void Fn30(); virtual void Fn38();
    virtual void Fn40(); virtual void Fn48(); virtual void Fn50(); virtual void Fn58();
    virtual void Fn60();
    virtual int GetValue();                            // +0x68

    unsigned char nKind;                               // +0x08
    char _unk0x09[0x1F];
    unsigned char nType;                               // +0x28
    char _unk0x29[0x58 - 0x29];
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
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                    return D2_ReportSizeComparison(&site, &n, &nSize);
                }())
                __debugbreak();
        }
        return pData[n];
    }
};




class LootFilterRuleDetailsListEntry
{
public:
    virtual void Fn00(); virtual void Fn08();
    virtual void SetCheckState(unsigned char nState, bool bArg2, bool bArg3);   // +0x10

    char _unk0x08[0x8];
    LootFilterValueRecord* pValue;                     // +0x10
    char _unk0x18[0x10];
    unsigned char nType;                               // +0x28
    char _unk0x29[0xF];
    LootFilterRule* pRule;                             // +0x38
    char _unk0x40[0x8];
    LootFilterOptionVector tOptions;                   // +0x48

    void RefreshCheckbox(bool bArg);
};

// 0x000000014151F650
void LootFilterRuleDetailsListEntry::RefreshCheckbox(bool bArg)
{
    if (!pRule || !pValue)
    {
#line 270 "D2Client\\src\\UI\\Widgets\\LootFilterRuleDetailsListEntry.cpp"
        sub_000000014123B050_Log("RuleDetailListEntry_Subcategory", 3, __FILE__, __LINE__, "Tried to refresh checkbox state when entry is not initialized yet");
        return;
    }

    const unsigned long long nCount = tOptions.size();
    if (nCount < 1)
    {
#line 277 "D2Client\\src\\UI\\Widgets\\LootFilterRuleDetailsListEntry.cpp"
        sub_000000014123B050_Log("RuleDetailListEntry_Subcategory", 3, __FILE__, __LINE__, "Failed to refresh checkbox, Subcategory %s has no child items", pValue->szName);
        return;
    }

    bool bFound = false;
    unsigned char nState;
    LootFilterOptionVector& tList = tOptions;
    for (int i = 0; i < nCount; ++i)
    {
        if (tList[i].nKind == 3)
        {
            continue;
        }

        if (pValue->bScaled)
        {
            LootFilterRule* pEntryRule = pRule;
            if (pEntryRule->pCondition && !sub_00000001401BFDA0_SetValue(pEntryRule, tList[i].GetValue()))
            {
                continue;
            }
        }

        if (!bFound)
        {
            nState = tList[i].nType;
            bFound = true;
        }
        else if (tList[i].nType != nState)
        {
            nState = 2;
            break;
        }
    }

    if (bFound && nState != nType)
    {
        SetCheckState(nState, bArg, false);
    }
}
