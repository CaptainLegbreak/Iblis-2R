struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget
{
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
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
WidgetType* sub_0000000140C765E0();   // 0x0000000140C765E0
// iblis: differs this caller compares the returned type pointer with each ancestor of the child's type

// Finds the child named "ScrollSpeechWidget" and returns it when its type is (or derives from) the scroll speech
// widget type; otherwise null.
// 0x0000000140C3DAE0
Widget* sub_0000000140C3DAE0(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, "ScrollSpeechWidget");
    if (!child)
        return nullptr;
    WidgetType* expected = sub_0000000140C765E0();
    for (WidgetType* type = child->type(); type; type = type->parent)
    {
        if (type == expected)
            return child;
    }
    return nullptr;
}
