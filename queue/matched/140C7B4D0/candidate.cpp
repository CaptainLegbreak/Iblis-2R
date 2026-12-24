struct WidgetType_140C7B4D0 {
    unsigned char reserved[16];
    WidgetType_140C7B4D0* parent;
};
struct Widget_140C7B4D0 {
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
    virtual WidgetType_140C7B4D0* type() = 0;
    unsigned char reserved[0x50];
    Widget_140C7B4D0** children;                      // 0x58
    unsigned long long childCount;          // 0x60
};
WidgetType_140C7B4D0* sub_00000001406063D0(); // 0x1406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140C7B4D0
Widget_140C7B4D0* sub_0000000140C7B4D0(Widget_140C7B4D0* root)
{
    Widget_140C7B4D0* first = nullptr;
    if (root->childCount > 0)
        first = root->children[0];
    Widget_140C7B4D0*& child = first;
    if (!child)
        return nullptr;
    WidgetType_140C7B4D0* expected = sub_00000001406063D0();
    for (WidgetType_140C7B4D0* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
