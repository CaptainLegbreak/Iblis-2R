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
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void notify(Widget*) = 0;
    unsigned char padding[40];
    Widget* parent;
    unsigned char gap[32];
    Widget** children;
    unsigned long long count;
    unsigned char tail[1328];
    Widget* owner;
};
WidgetType* sub_00000001406B1EA0(); // 0x1406B1EA0
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.

// 0x1406739B0
void sub_00000001406739B0(Widget* root)
{
    for (Widget* panel = root->parent; panel; panel = panel->parent) {
        WidgetType* expected = sub_00000001406B1EA0();
        for (WidgetType* type = panel->type(); type; type = type->parent) {
            if (type == expected) {
                panel->notify(root);
                return;
            }
        }
    }
}
