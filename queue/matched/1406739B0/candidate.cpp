// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406739B0 {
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
    virtual void notify(Widget_1406739B0*) = 0;
    unsigned char padding[40];
    Widget_1406739B0* parent;
    unsigned char gap[32];
    Widget_1406739B0** children;
    unsigned long long count;
    unsigned char tail[1328];
    Widget_1406739B0* owner;
};
WidgetType* sub_00000001406B1EA0(); // 0x1406B1EA0
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.

// 0x1406739B0
void sub_00000001406739B0(Widget_1406739B0* root)
{
    for (Widget_1406739B0* panel = root->parent; panel; panel = panel->parent) {
        WidgetType* expected = sub_00000001406B1EA0();
        for (WidgetType* type = panel->type(); type; type = type->parent) {
            if (type == expected) {
                panel->notify(root);
                return;
            }
        }
    }
}
