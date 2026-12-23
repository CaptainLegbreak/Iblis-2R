// 0x0000000140D09130  panel initialisation: runs the base step, then looks up the profile-code text box by name,
// keeping it only if it has the expected widget type.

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

struct Panel_140D09130 : Widget
{
    char pad0x08[0x1D0];
    Widget* pCodeTextBox;     // 0x1D8
};

void sub_0000000140CEC490(Panel_140D09130* pPanel);   // 0x0000000140CEC490
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it

inline Widget* FindTyped_140D09130(Panel_140D09130* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140675C90();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140D09130
void sub_0000000140D09130(Panel_140D09130* pPanel)
{
    sub_0000000140CEC490(pPanel);
    pPanel->pCodeTextBox = FindTyped_140D09130(pPanel, "ProfileCodeTextBox");
}
