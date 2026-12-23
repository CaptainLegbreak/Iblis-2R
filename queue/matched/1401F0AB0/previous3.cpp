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
    virtual void setFirst(bool) = 0;
    virtual void setSecond(bool) = 0;
    virtual WidgetType* type() = 0;
    unsigned char reserved[136];
    int value;
    unsigned char gap[212];
    Widget* selected;
    unsigned char padding[104];
    int saved;
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
extern const char g_000000014172114C[]; // 0x14172114C
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_000000014066BE80(); // 0x14066BE80
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

extern const char g_0000000141721140[]; // 0x141721140

// 0x1401F0AB0
void sub_00000001401F0AB0(Widget* root)
{
    root->selected = static_cast<Widget*>(((void*)sub_0000000140667550((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(root)), g_0000000141721140)));
    if (root->selected) {
        root->selected->setFirst(false);
        root->selected->setSecond(false);
    }
    Widget* child = UI_FindDescendantByName(root, g_000000014172114C);
    if (!child)
        return;
    WidgetType* expected = sub_000000014066BE80();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            {
                root->saved = child->value;
                return;
            }
    }
    return;
}
