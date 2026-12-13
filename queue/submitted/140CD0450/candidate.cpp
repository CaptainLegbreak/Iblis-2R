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
extern const char g_0000000141719840[]; // 0x141719840
struct UI;
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
WidgetType* sub_0000000140CF7190(); // 0x140CF7190
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140CD0450
Widget* sub_0000000140CD0450()
{
    if (!g_0000000141EF6910)
        return nullptr;
    Widget* child = sub_000000014068FC60(g_0000000141EF6910, g_0000000141719840);
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140CF7190();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
