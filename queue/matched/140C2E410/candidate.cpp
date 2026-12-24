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
WidgetType* sub_0000000140C56C90(); // 0x140C56C90
// iblis: differs this caller uses the returned type pointer, compared with each widget ancestor; other callers ignore it.

// 0x140C2E410
Widget* sub_0000000140C2E410()
{
    if (!g_0000000141E076A8)
        return nullptr;
    Widget* child = sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(9));
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140C56C90();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
