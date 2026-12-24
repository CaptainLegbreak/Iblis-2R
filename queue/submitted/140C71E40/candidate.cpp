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
const char* sub_0000000140C71C80(void* pThis, int nPanel);   // 0x0000000140C71C80
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140
WidgetType* sub_0000000140C89F90(); // 0x140C89F90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct Panel_140C71E40 { unsigned char reserved[0x3FC]; int nPanel; };

// 0x140C71E40
Widget* sub_0000000140C71E40(Panel_140C71E40* pThis)
{
    const char* name = sub_0000000140C71C80(pThis, pThis->nPanel);
    if (!g_0000000141E076A8)
        return nullptr;
    Widget* child = sub_0000000140620140(g_0000000141E076A8, name);
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140C89F90();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
