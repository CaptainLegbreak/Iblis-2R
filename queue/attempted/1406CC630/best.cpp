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
struct Panel_1406CC630 : Widget
{
    char aPad[0x55C - 8];
    int nIndex;
    char aPad560[0x40];
    Widget* pChild;
};
struct PanelGroup { char aPad[0x190]; Panel_1406CC630* pPanel; };
struct UI { char aPad[0xD0]; PanelGroup* group; };
extern UI* g_0000000141EF6910; // 0x141EF6910
WidgetType& sub_00000001406B29F0(); // 0x1406B29F0
// iblis: differs The caller consumes the returned widget type.
Widget* sub_00000001406CC6D0(Widget* root); // 0x1406CC6D0
Widget* sub_00000001406C1920(Widget*, int); // 0x1406C1920

// 0x00000001406CC630
Widget* sub_00000001406CC630(Widget* root)
{
    Panel_1406CC630* panel = g_0000000141EF6910->group->pPanel;
    if (panel)
    {
        WidgetType* expected = &sub_00000001406B29F0();
        for (WidgetType* type = panel->type(); type; type = type->parent)
            if (type == expected)
                goto found;
    }
    panel = nullptr;
found:
    Widget* child = sub_00000001406CC6D0(root);
    if (child && panel && panel->pChild == child)
        return sub_00000001406C1920(child, panel->nIndex);
    return nullptr;
}
