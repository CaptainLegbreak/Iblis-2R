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
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
WidgetType* sub_0000000140CE3180();   // 0x0000000140CE3180
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void declaration ignores the return value.
void sub_0000000140CE8A40(Widget* pPanel);   // 0x0000000140CE8A40

// Finds the video options panel and, when it is one, refreshes it.
// 0x0000000140CE3D60
void sub_0000000140CE3D60()
{
    if (!g_0000000141EF6910)
        return;
    Widget* pChild = sub_000000014068FC60(g_0000000141EF6910, "VideoOptionsPanel");
    if (!pChild)
        return;
    WidgetType* pExpected = sub_0000000140CE3180();
    for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
        {
            sub_0000000140CE8A40(pChild);
            return;
        }
    }
}
