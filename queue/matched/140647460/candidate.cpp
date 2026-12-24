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

struct Panel_140647460 : Widget
{
    char unk0x008[0x1C8 - 0x8];
    Widget* pOk;                            // 0x1C8
    char unk0x1D0[0x1E8 - 0x1D0];
    Widget* pReportType;                    // 0x1E8
    Widget* pBugDescription;                // 0x1F0
    Widget* pReportConfirmation;            // 0x1F8
    Widget* pErrorLabel;                    // 0x200
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406559B0();   // 0x00000001406559B0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406120A0();   // 0x00000001406120A0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140647460(Panel_140647460* pPanel, const char* szName)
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
// 0x0000000140647460
void sub_0000000140647460(Panel_140647460* pPanel)
{
    pPanel->pReportType = FindTyped_140647460<sub_00000001406559B0>(pPanel, "ReportType");
    pPanel->pBugDescription = FindTyped_140647460<sub_00000001406120A0>(pPanel, "BugDescription");
    pPanel->pReportConfirmation = FindTyped_140647460<sub_00000001406063D0>(pPanel, "ReportConfirmation");
    pPanel->pErrorLabel = FindTyped_140647460<sub_00000001406063D0>(pPanel, "ErrorLabel");
    pPanel->pOk = FindTyped_140647460<sub_00000001405FC760>(pPanel, "Ok");
}
