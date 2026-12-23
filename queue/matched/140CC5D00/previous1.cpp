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
struct ProfilePanel_140CC5D00 : Widget {
    unsigned char reserved[0x1A8];
    Widget* deleteLabel;   // 0x1B0
};
void sub_0000000140CEC490(ProfilePanel_140CC5D00*);   // 0x0000000140CEC490
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_0000000140675C90(); // 0x140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type, so it needs the result

// Runs the base set-up, then finds the "DeleteProfileLabel" child and keeps it when its type derives from the label
// type (null otherwise).
// 0x0000000140CC5D00
void sub_0000000140CC5D00(ProfilePanel_140CC5D00* panel)
{
    sub_0000000140CEC490(panel);
    Widget* child = UI_FindDescendantByName(panel, "DeleteProfileLabel");
    if (child) {
        WidgetType* expected = sub_0000000140675C90();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                goto done;
            }
        }
    }
    child = nullptr;
done:
    panel->deleteLabel = child;
}
