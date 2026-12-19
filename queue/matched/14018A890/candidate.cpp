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
    unsigned char reserved[136];
    int value;
};
extern const char g_000000014171E070[]; // 0x14171E070
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_000000014066BE80(); // 0x14066BE80
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x14018A890
void sub_000000014018A890(Widget* root, int value)
{
    Widget* child = UI_FindDescendantByName(root, g_000000014171E070);
    if (!child)
        return;
    WidgetType* expected = sub_000000014066BE80();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            {
                child->value = value;
                return;
            }
    }
    return;
}
