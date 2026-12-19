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
    unsigned char reserved[352];
    Widget* selected;
};
extern const char g_00000001417442F0[]; // 0x1417442F0
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_0000000140675C90(); // 0x140675C90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1406AB160
void sub_00000001406AB160(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, g_00000001417442F0);
    if (child) {
        WidgetType* expected = sub_0000000140675C90();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                goto done;
            }
        }
    }
    child = nullptr;
done:
    root->selected = child;
}
