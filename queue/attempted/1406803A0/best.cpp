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
struct Container_1406803A0 {
    unsigned char reserved[0x58];
    Widget** children;           // 0x58
    unsigned long long count;    // 0x60
};
WidgetType* sub_00000001406B29F0(); // 0x1406B29F0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// Returns the container's first child if it is of the expected widget type (or derives from it).
// 0x1406803A0
Widget* sub_00000001406803A0(Container_1406803A0* container)
{
    if (!(container->count > 0))
        return nullptr;
    Widget* child = container->children[0];
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001406B29F0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
