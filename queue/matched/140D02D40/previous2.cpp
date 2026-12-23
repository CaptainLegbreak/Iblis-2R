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
    unsigned char reserved[0x168];
    Widget* pSelected0x170;
};
extern const char g_0000000141793C78[]; // 0x141793C78
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_000000014067EB70(); // 0x14067EB70
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140D02D40
void sub_0000000140D02D40(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, g_0000000141793C78);
    if (child) {
        WidgetType* expected = sub_000000014067EB70();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                goto done;
            }
        }
    }
    child = nullptr;
done:
    root->pSelected0x170 = child;
}
