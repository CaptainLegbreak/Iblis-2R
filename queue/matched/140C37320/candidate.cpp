// 0x0000000140C37320  panel initialisation: runs the base step, then looks up the profile-code
// text box and the confirm button by name, keeping each only if it has the expected widget type.

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;   // 0x10
};

struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;   // 0x58
};

struct Panel_140C6B980 : Widget
{
    char pad0x08[0x1D0];
    Widget* pCodeTextBox;     // 0x1D8
    Widget* pConfirm;         // 0x1E0
};

void sub_0000000140C6B980(Panel_140C6B980* pThis);   // 0x0000000140C6B980
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrapper ignores it

template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140C37320(Panel_140C6B980* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pExpected = pfnType();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140C37320
void sub_0000000140C37320(Panel_140C6B980* pPanel)
{
    sub_0000000140C6B980(pPanel);
    pPanel->pCodeTextBox = FindTyped_140C37320<sub_00000001406063D0>(pPanel, "ProfileCodeTextBox");
    pPanel->pConfirm = FindTyped_140C37320<sub_00000001405FC760>(pPanel, "Confirm");
}
