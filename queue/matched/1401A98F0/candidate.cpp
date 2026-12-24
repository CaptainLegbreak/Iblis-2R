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
const char* sub_000000014008FF60(int); // 0x14008FF60
struct UI;
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140
WidgetType* sub_00000001401A5480(); // 0x1401A5480
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1401A98F0
Widget* sub_00000001401A98F0()
{
    if (!g_0000000141E076A8)
        return nullptr;
    Widget* child = sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(24));
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001401A5480();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
