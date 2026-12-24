// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct sub_00000001401B1240_Object {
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
    virtual void notify(sub_00000001401B1240_Object*) = 0;
    unsigned char padding[40];
    sub_00000001401B1240_Object* parent;
    unsigned char gap[32];
    sub_00000001401B1240_Object** children;
    unsigned long long count;
    unsigned char tail[1328];
    sub_00000001401B1240_Object* owner;
};
WidgetType* sub_00000001406426E0(); // 0x1406426E0
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.

// 0x140604100
void sub_0000000140604100(sub_00000001401B1240_Object* root)
{
    for (sub_00000001401B1240_Object* panel = root->parent; panel; panel = panel->parent) {
        WidgetType* expected = sub_00000001406426E0();
        for (WidgetType* type = panel->type(); type; type = type->parent) {
            if (type == expected) {
                panel->notify(root);
                return;
            }
        }
    }
}
