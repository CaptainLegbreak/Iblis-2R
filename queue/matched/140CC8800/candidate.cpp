struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
};

struct Panel_140CC8800 : Widget
{
    char unk0x008[0x178 - 0x8];
    Widget* pProfileDropdown;               // 0x178
    Widget* pProfileOptions;                // 0x180
    Widget* pNoRulesText;                   // 0x188
    Widget* pRuleSummaryList;               // 0x190
    Widget* pRuleButtonContainer;           // 0x198
    Widget* pRuleListContainer;             // 0x1A0
    Widget* pAddProfile;                    // 0x1A8
    Widget* pImportProfile;                 // 0x1B0
    Widget* pNewRule;                       // 0x1B8
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406AEE40();   // 0x00000001406AEE40
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140666BF0();   // 0x0000000140666BF0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CC8800(Panel_140CC8800* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// Looks up the panel's child widgets by name.
// 0x0000000140CC8800
void sub_0000000140CC8800(Panel_140CC8800* pPanel)
{
    pPanel->pProfileDropdown = FindTyped_140CC8800<sub_00000001406C5290>(pPanel, "ProfileDropdown");
    pPanel->pProfileOptions = FindTyped_140CC8800<sub_000000014066C0A0>(pPanel, "ProfileOptions");
    pPanel->pRuleSummaryList = FindTyped_140CC8800<sub_00000001406AEE40>(pPanel, "RuleSummaryList");
    pPanel->pNoRulesText = FindTyped_140CC8800<sub_0000000140675C90>(pPanel, "NoRulesText");
    pPanel->pRuleButtonContainer = FindTyped_140CC8800<sub_0000000140666BF0>(pPanel, "RuleButtonContainer");
    pPanel->pRuleListContainer = FindTyped_140CC8800<sub_0000000140666BF0>(pPanel, "RuleListContainer");
    pPanel->pAddProfile = FindTyped_140CC8800<sub_000000014066C0A0>(pPanel, "AddProfile");
    pPanel->pImportProfile = FindTyped_140CC8800<sub_000000014066C0A0>(pPanel, "ImportProfile");
    pPanel->pNewRule = FindTyped_140CC8800<sub_000000014066C0A0>(pPanel, "NewRule");
}
