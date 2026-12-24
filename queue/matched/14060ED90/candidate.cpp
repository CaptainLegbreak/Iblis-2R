// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Rect { int x, y, width, height; };
struct Widget_14060ED90 {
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
Widget_14060ED90* UI_FindDescendantByName(Widget_14060ED90*, const char*); // 0x1405F7CC0
// iblis: differs matched before the verified tree settled this declaration
WidgetType* sub_00000001406063D0(); // 0x1406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

Widget_14060ED90* sub_000000014060E970(Widget_14060ED90*); // 0x14060E970
// iblis: differs matched before the verified tree settled this declaration

// 0x14060ED90
void sub_000000014060ED90(Widget_14060ED90* root)
{
    root->pending = false;
    Widget_14060ED90* child = UI_FindDescendantByName(root, "TextBox");
    if (child) {
        WidgetType* expected = sub_00000001406063D0();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                child->bounds = root->savedBounds;
                break;
            }
        }
    }
    Widget_14060ED90* other = sub_000000014060E970(root);
    if (other)
        other->value = root->savedValue;
}
