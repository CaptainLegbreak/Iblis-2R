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
};
struct Toggle_1401EBB30 : Widget {
    unsigned char reserved[0xA88 - 8];
    bool checked;                       // 0xA88
};
extern const char g_0000000141720AA8[]; // 0x141720AA8
Widget* sub_0000000140667600(Widget*, const char*); // 0x140667600
WidgetType* sub_000000014067B4F0(); // 0x14067B4F0
// iblis: differs This caller compares the returned type pointer with each widget ancestor.

// Finds the "ShowPreviousLadderSeasonToggle" child and returns its checked state when it is a toggle.
// 0x1401EBB30
bool sub_00000001401EBB30(Widget* root)
{
    Widget* child = sub_0000000140667600(root, g_0000000141720AA8);
    if (!child)
        return false;
    WidgetType* expected = sub_000000014067B4F0();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            return static_cast<Toggle_1401EBB30*>(child)->checked;
    }
    return false;
}
