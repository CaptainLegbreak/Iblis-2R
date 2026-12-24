// iblis: std:c++17
struct WidgetType { char reserved[16]; WidgetType* parent; };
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
    virtual WidgetType* type() const noexcept = 0;
};
struct Panel_14065CC10 : Widget
{
    char aPad[0x55C - 8];
    int nIndex;
    char aPad560[0x40];
    Widget* pChild;
};
struct PanelGroup { char aPad[0x190]; Panel_14065CC10* pPanel; };
struct UI { char aPad[0xD0]; PanelGroup* group; };
extern UI* g_0000000141E076A8; // 0x141E076A8
WidgetType& sub_0000000140643200(); // 0x140643200
// iblis: differs The caller consumes the returned widget type.
Widget* sub_000000014065CCB0(Widget* root); // 0x14065CCB0
Widget* sub_0000000140651FE0(Widget*, int); // 0x140651FE0

// 0x000000014065CC10
Widget* sub_000000014065CC10(Widget* root)
{
    Panel_14065CC10* panel = g_0000000141E076A8->group->pPanel;
    if (panel)
    {
        WidgetType* expected = &sub_0000000140643200();
        for (WidgetType* type = panel->type(); type; type = type->parent)
            if (type == expected)
                goto found;
    }
    panel = nullptr;
found:
    Widget* child = sub_000000014065CCB0(root);
    if (child && panel && panel->pChild == child)
        return sub_0000000140651FE0(child, panel->nIndex);
    return nullptr;
}
