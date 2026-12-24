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
WidgetType* sub_0000000140C70590(); // 0x140C70590
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140C8A790
Widget* sub_0000000140C8A790()
{
    if (!g_0000000141E076A8)
        return nullptr;
    Widget* child = sub_0000000140620140(g_0000000141E076A8, "LootFilterRuleDetailsPanel");
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140C70590();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
