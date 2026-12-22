struct WidgetType_140CFE2D0 {
    unsigned char reserved[16];
    WidgetType_140CFE2D0* parent;
};
struct Widget_140CFE2D0 {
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
    virtual WidgetType_140CFE2D0* type() = 0;
    unsigned char reserved[0x50];
    Widget_140CFE2D0** children;                      // 0x58
    unsigned long long childCount;          // 0x60
};
WidgetType_140CFE2D0* sub_0000000140675C90(); // 0x140675C90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140CFE2D0
Widget_140CFE2D0* sub_0000000140CFE2D0(Widget_140CFE2D0* root)
{
    Widget_140CFE2D0* first = nullptr;
    if (root->childCount > 0)
        first = root->children[0];
    Widget_140CFE2D0*& child = first;
    if (!child)
        return nullptr;
    WidgetType_140CFE2D0* expected = sub_0000000140675C90();
    for (WidgetType_140CFE2D0* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
