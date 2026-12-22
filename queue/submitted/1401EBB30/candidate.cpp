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
    unsigned char unk0x008[0xA80];
    bool bOn;                              // 0xA88
};
extern const char g_0000000141720AA8[]; // 0x141720AA8
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_000000014067B4F0(); // 0x14067B4F0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

static __forceinline bool IsA(Widget* child, WidgetType* expected)
{
    for (WidgetType* type = child->type(); type; type = type->parent)
        if (type == expected)
            return true;
    return false;
}

// Whether the ShowPreviousLadderSeasonToggle descendant is there, is of the expected type and has its flag at 0xA88 set.
// 0x00000001401EBB30
bool sub_00000001401EBB30(Widget* root)
{
    Widget* child = UI_FindDescendantByName(root, g_0000000141720AA8);
    bool result = false;
    if (child)
    {
        if (IsA(child, sub_000000014067B4F0()))
            result = child->bOn;
    }
    return result;
}
