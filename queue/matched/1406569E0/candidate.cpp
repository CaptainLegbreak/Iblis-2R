// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1406569E0 {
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
struct UI;
extern UI* g_0000000141E076A8; // 0x141E076A8
extern Widget_1406569E0* g_0000000141E07B48; // 0x141E07B48
Widget_1406569E0* sub_0000000140620140(UI*, const char*); // 0x140620140
// iblis: differs matched before the verified tree settled this declaration
WidgetType* sub_0000000140655CC0(); // 0x140655CC0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1406569E0
Widget_1406569E0* sub_00000001406569E0(Widget_1406569E0* root)
{
    if (!g_0000000141E076A8)
        return nullptr;
    Widget_1406569E0* child = sub_0000000140620140(g_0000000141E076A8, "DropdownListContents");
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140655CC0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            {
                if (!child->active || g_0000000141E07B48 != root)
                    return nullptr;
                return child;
            }
    }
    return nullptr;
}
