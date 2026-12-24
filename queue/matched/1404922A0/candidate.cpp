// Finds the "Legend" widget inside the "PlayPanel" panel, returning it only when it is of the expected widget type.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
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
    virtual WidgetType* type() = 0;
};
struct UI;
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_0000000140600220(); // 0x140600220
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// The UI's checked cast: the widget when its type chain reaches the expected type, otherwise null.
inline Widget* CastWidget_1404922A0(Widget* widget)
{
    if (widget) {
        WidgetType* expected = sub_0000000140600220();
        for (WidgetType* type = widget->type(); type; type = type->parent) {
            if (type == expected)
                return widget;
        }
    }
    return nullptr;
}

// 0x1404922A0
Widget* sub_00000001404922A0()
{
    if (!g_0000000141E076A8)
        return nullptr;
    Widget* panel = sub_0000000140620140(g_0000000141E076A8, "PlayPanel");
    if (!panel)
        return nullptr;
    return CastWidget_1404922A0(UI_FindDescendantByName(panel, "Legend"));
}
