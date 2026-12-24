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
    unsigned char reserved[136];
    int value;
};
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_00000001405FC540(); // 0x1405FC540
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140156130
void sub_0000000140156130(Widget* root, int value)
{
    Widget* child = UI_FindDescendantByName(root, "Background");
    if (!child)
        return;
    WidgetType* expected = sub_00000001405FC540();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            {
                child->value = value;
                return;
            }
    }
    return;
}
