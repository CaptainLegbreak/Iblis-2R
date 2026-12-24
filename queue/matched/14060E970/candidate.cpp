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
    unsigned char reserved[3516];
    bool active;
};
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_00000001405FC540(); // 0x1405FC540
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x14060E970
Widget* sub_000000014060E970(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, "Image");
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001405FC540();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
