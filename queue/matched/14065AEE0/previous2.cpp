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
extern const char g_000000014173D240[]; // 0x14173D240
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_00000001406771B0(); // 0x1406771B0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x14065AEE0
Widget* sub_000000014065AEE0(Widget* root)
{
    Widget* child = static_cast<Widget*>(((void*)sub_0000000140667550((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(root)), g_000000014173D240)));
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001406771B0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child;
    }
    return nullptr;
}
