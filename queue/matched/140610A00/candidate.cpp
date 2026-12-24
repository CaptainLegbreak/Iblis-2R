struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_140610A00 {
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
    Widget_140610A00** children;                      // 0x58
    unsigned long long childCount;          // 0x60
};
WidgetType* sub_0000000140643200(); // 0x140643200
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140610A00
Widget_140610A00* sub_0000000140610A00(Widget_140610A00* root)
{
    Widget_140610A00* first = nullptr;
    if (root->childCount > 0)
        first = root->children[0];
    Widget_140610A00*& child = first;
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140643200();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
