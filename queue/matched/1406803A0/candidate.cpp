struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406803A0 {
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
    unsigned char reserved[0x50];
    Widget_1406803A0** children;                      // 0x58
    unsigned long long childCount;          // 0x60
};
WidgetType* sub_00000001406B29F0(); // 0x1406B29F0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1406803A0
Widget_1406803A0* sub_00000001406803A0(Widget_1406803A0* root)
{
    Widget_1406803A0* first = nullptr;
    if (root->childCount > 0)
        first = root->children[0];
    Widget_1406803A0*& child = first;
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001406B29F0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
