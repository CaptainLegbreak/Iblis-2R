// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_140610730 {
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
    Widget_140610730* parent;
    unsigned char gap[32];
    Widget_140610730** children;
    unsigned long long count;
    unsigned char tail[1328];
    Widget_140610730* owner;
};
struct Group {
    unsigned char reserved[376];
    Widget_140610730* first;
    unsigned char gap[16];
    Widget_140610730* second;
};
struct UI {
    unsigned char reserved[208];
    Group* group;
};
extern UI* g_0000000141E076A8; // 0x141E076A8
WidgetType* sub_0000000140643200(); // 0x140643200
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.

// 0x140610730
Widget_140610730* sub_0000000140610730(Widget_140610730* root)
{
    Widget_140610730* child = g_0000000141E076A8->group->second;
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140643200();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected) {
            if (child->owner != root)
                return nullptr;
            return child;
        }
    }
    return nullptr;
}
