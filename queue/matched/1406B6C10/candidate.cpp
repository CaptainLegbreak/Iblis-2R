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

struct Panel_1406B6C10 : Widget
{
    char unk0x008[0x1C8 - 0x8];
    Widget* pOk;                            // 0x1C8
    char unk0x1D0[0x1E8 - 0x1D0];
    Widget* pReportType;                    // 0x1E8
    Widget* pBugDescription;                // 0x1F0
    Widget* pReportConfirmation;            // 0x1F8
    Widget* pErrorLabel;                    // 0x200
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140681A50();   // 0x0000000140681A50
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_1406B6C10(Panel_1406B6C10* pPanel, const char* szName)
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
// 0x00000001406B6C10
void sub_00000001406B6C10(Panel_1406B6C10* pPanel)
{
    pPanel->pReportType = FindTyped_1406B6C10<sub_00000001406C5290>(pPanel, "ReportType");
    pPanel->pBugDescription = FindTyped_1406B6C10<sub_0000000140681A50>(pPanel, "BugDescription");
    pPanel->pReportConfirmation = FindTyped_1406B6C10<sub_0000000140675C90>(pPanel, "ReportConfirmation");
    pPanel->pErrorLabel = FindTyped_1406B6C10<sub_0000000140675C90>(pPanel, "ErrorLabel");
    pPanel->pOk = FindTyped_1406B6C10<sub_000000014066C0A0>(pPanel, "Ok");
}
