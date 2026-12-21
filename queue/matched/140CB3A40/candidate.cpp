// 0x0000000140CB3A40  panel initialisation: runs the base step, then looks up the profile-code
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

struct Panel_140CB3A40 : Widget
{
    char pad0x08[0x1D0];
    Widget* pCodeTextBox;     // 0x1D8
    Widget* pConfirm;         // 0x1E0
};

extern const char g_0000000141794458[];   // 0x0000000141794458
extern const char g_000000014171EA38[];   // 0x000000014171EA38

void sub_0000000140CEC490(Panel_140CB3A40* pPanel);   // 0x0000000140CEC490
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrapper ignores it

template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CB3A40(Panel_140CB3A40* pPanel, const char* szName)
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

// 0x0000000140CB3A40
void sub_0000000140CB3A40(Panel_140CB3A40* pPanel)
{
    sub_0000000140CEC490(pPanel);
    pPanel->pCodeTextBox = FindTyped_140CB3A40<sub_0000000140675C90>(pPanel, g_0000000141794458);
    pPanel->pConfirm = FindTyped_140CB3A40<sub_000000014066C0A0>(pPanel, g_000000014171EA38);
}
