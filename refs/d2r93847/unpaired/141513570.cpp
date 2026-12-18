// D2Client loot filter (LootFilterRuleViewModel.cpp): sets the rule's value at +0x30, BC_VERIFY(m_rule) first.
// Written from the disassembly.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct sub_0000000141513570_Rule
{
    char _unk0x00[0x30];
    int nValue;                                      // +0x30
};

struct sub_0000000141513570_ViewModel
{
    sub_0000000141513570_Rule* m_rule;               // +0x00
};

// 0x0000000141513570
void sub_0000000141513570(sub_0000000141513570_ViewModel* pViewModel, int nValue)
{
    if (!pViewModel->m_rule)
    {
        if ([](...) -> bool {
#line 331 "D2Client\\src\\UI\\Widgets\\LootFilterRuleViewModel.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Verification Failed", "BC_VERIFY: m_rule" };
            return D2_ReportDetailedAssert(&site); }())
            __debugbreak();
        return;
    }

    pViewModel->m_rule->nValue = nValue;
}
