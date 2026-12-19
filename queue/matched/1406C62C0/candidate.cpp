// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406C62C0 {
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
    unsigned char reserved[73];
    bool active;
};
extern const char g_00000001417465A0[]; // 0x1417465A0
struct UI;
extern UI* g_0000000141EF6910; // 0x141EF6910
extern Widget_1406C62C0* g_0000000141EF6E18; // 0x141EF6E18
// iblis: differs matched before the verified tree settled this declaration
Widget_1406C62C0* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
// iblis: differs matched before the verified tree settled this declaration
WidgetType* sub_00000001406C55A0(); // 0x1406C55A0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1406C62C0
Widget_1406C62C0* sub_00000001406C62C0(Widget_1406C62C0* root)
{
    if (!g_0000000141EF6910)
        return nullptr;
    Widget_1406C62C0* child = sub_000000014068FC60(g_0000000141EF6910, g_00000001417465A0);
    if (!child)
        return nullptr;
    WidgetType* expected = sub_00000001406C55A0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            {
                if (!child->active || g_0000000141EF6E18 != root)
                    return nullptr;
                return child;
            }
    }
    return nullptr;
}
