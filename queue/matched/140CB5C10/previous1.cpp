// 0x0000000140CB5C10  panel initialisation: runs the base step, then looks up the delete-rule label by name,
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

struct Panel_140CB5C10 : Widget
{
    char pad0x08[0x1A8];
    Widget* pDeleteLabel;     // 0x1B0
};

void sub_0000000140CEC490(Panel_140CB5C10* pPanel);   // 0x0000000140CEC490
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it

inline Widget* FindTyped_140CB5C10(Panel_140CB5C10* pPanel, const char* szName)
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

// 0x0000000140CB5C10
void sub_0000000140CB5C10(Panel_140CB5C10* pPanel)
{
    sub_0000000140CEC490(pPanel);
    pPanel->pDeleteLabel = FindTyped_140CB5C10(pPanel, "DeleteRuleLabel");
}
