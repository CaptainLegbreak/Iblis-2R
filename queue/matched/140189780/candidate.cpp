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

struct Panel_140189780 : Widget
{
    char unk0x008[0x440 - 0x8];
    Widget* pLegend;                        // 0x440
    Widget* pTabs;                          // 0x448
    Widget* pSwitcherTabs;                  // 0x450
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_000000014066E670();   // 0x000000014066E670
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140189780(Panel_140189780* pPanel, const char* szName)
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

// Looks up the legend and the two tab widgets; the switcher tabs default to the plain ones.
// 0x0000000140189780
void sub_0000000140189780(Panel_140189780* pPanel)
{
    pPanel->pLegend = FindTyped_140189780<sub_000000014066E670>(pPanel, "Legend");
    pPanel->pTabs = FindTyped_140189780<sub_0000000140668440>(pPanel, "Tabs");
    pPanel->pSwitcherTabs = FindTyped_140189780<sub_0000000140668440>(pPanel, "UISwitcherTabs");
    if (!pPanel->pSwitcherTabs)
        pPanel->pSwitcherTabs = pPanel->pTabs;
}
