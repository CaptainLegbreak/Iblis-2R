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
    unsigned char reserved[3516];
    bool active;
};
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_00000001405F8B00(); // 0x1405F8B00
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1401A79E0
bool sub_00000001401A79E0(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, "BankTabs");
    if (!child)
        return false;
    WidgetType* expected = sub_00000001405F8B00();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return child->active;
    }
    return false;
}
