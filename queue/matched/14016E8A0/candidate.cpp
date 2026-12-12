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
const char* sub_00000001400A0720(int); // 0x1400A0720
struct UI;
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
WidgetType* sub_00000001401E48F0(); // 0x1401E48F0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x14016E8A0
Widget* sub_000000014016E8A0()
{
    if (!g_0000000141EF6910)
        return nullptr;
    Widget* child = sub_000000014068FC60(g_0000000141EF6910, sub_00000001400A0720(11));
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001401E48F0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
