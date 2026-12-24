struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Panel {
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
Panel* sub_0000000140620140(UI*, const char*); // 0x140620140
WidgetType* sub_0000000140154CD0(); // 0x140154CD0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140156960
Panel* sub_0000000140156960()
{
    if (!g_0000000141E076A8)
        return nullptr;
    Panel* child = sub_0000000140620140(g_0000000141E076A8, "ControllerOverlay");
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140154CD0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
