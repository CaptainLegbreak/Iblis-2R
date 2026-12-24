// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_14064DE30 {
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
    unsigned char padding[40];
    Widget_14064DE30* parent;
    unsigned char gap[32];
    Widget_14064DE30** children;
    unsigned long long count;
    unsigned char tail[1328];
    Widget_14064DE30* owner;
};
WidgetType* sub_000000014065CE50(); // 0x14065CE50
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.
void sub_000000014065D0F0(Widget_14064DE30*, Widget_14064DE30*); // 0x14065D0F0

// 0x14064DE30
void sub_000000014064DE30(Widget_14064DE30* root)
{
    Widget_14064DE30* child = root->parent;
    if (!child)
        return;
    WidgetType* expected = sub_000000014065CE50();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected) {
            sub_000000014065D0F0(child, root);
            return;
        }
    }
    return;
}
