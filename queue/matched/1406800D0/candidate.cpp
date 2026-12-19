// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406800D0 {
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
    Widget_1406800D0* parent;
    unsigned char gap[32];
    Widget_1406800D0** children;
    unsigned long long count;
    unsigned char tail[1328];
    Widget_1406800D0* owner;
};
struct Group {
    unsigned char reserved[376];
    Widget_1406800D0* first;
    unsigned char gap[16];
    Widget_1406800D0* second;
};
struct UI {
    unsigned char reserved[208];
    Group* group;
};
extern UI* g_0000000141EF6910; // 0x141EF6910
WidgetType* sub_00000001406B29F0(); // 0x1406B29F0
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.

// 0x1406800D0
Widget_1406800D0* sub_00000001406800D0(Widget_1406800D0* root)
{
    Widget_1406800D0* child = g_0000000141EF6910->group->second;
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001406B29F0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected) {
            if (child->owner != root)
                return nullptr;
            return child;
        }
    }
    return nullptr;
}
