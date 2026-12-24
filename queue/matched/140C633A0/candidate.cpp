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
struct UI;
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140
WidgetType* sub_0000000140C627C0();   // 0x0000000140C627C0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void declaration ignores the return value.
void sub_0000000140C67F30(Widget* pPanel);   // 0x0000000140C67F30

// Finds the video options panel and, when it is one, refreshes it.
// 0x0000000140C633A0
void sub_0000000140C633A0()
{
    if (!g_0000000141E076A8)
        return;
    Widget* pChild = sub_0000000140620140(g_0000000141E076A8, "VideoOptionsPanel");
    if (!pChild)
        return;
    WidgetType* pExpected = sub_0000000140C627C0();
    for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
        {
            sub_0000000140C67F30(pChild);
            return;
        }
    }
}
