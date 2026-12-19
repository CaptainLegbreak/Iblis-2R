// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Rect { int x, y, width, height; };
struct Widget_14067E720 {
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
    unsigned char reserved[136];
    int value;
    unsigned char padding[40];
    Rect bounds;
    unsigned char gap[909];
    bool pending;
    unsigned char tail[982];
    Rect savedBounds;
    unsigned char space[16];
    int savedValue;
};
extern const char g_0000000141721DF0[]; // 0x141721DF0
Widget_14067E720* UI_FindDescendantByName(Widget_14067E720*, const char*); // 0x140667600
// iblis: differs matched before the verified tree settled this declaration
WidgetType* sub_0000000140675C90(); // 0x140675C90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

Widget_14067E720* sub_000000014067E300(Widget_14067E720*); // 0x14067E300
// iblis: differs matched before the verified tree settled this declaration

// 0x14067E720
void sub_000000014067E720(Widget_14067E720* root)
{
    root->pending = false;
    Widget_14067E720* child = UI_FindDescendantByName(root, g_0000000141721DF0);
    if (child) {
        WidgetType* expected = sub_0000000140675C90();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                child->bounds = root->savedBounds;
                break;
            }
        }
    }
    Widget_14067E720* other = sub_000000014067E300(root);
    if (other)
        other->value = root->savedValue;
}
