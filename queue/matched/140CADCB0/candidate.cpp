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
WidgetType* sub_0000000140CAB6C0(); // 0x140CAB6C0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

inline Widget* FindFocus_140CADCB0()
{
    if (g_0000000141E076A8)
    {
        Widget* pChild = sub_0000000140620140(g_0000000141E076A8, "LadderPanel");
        if (pChild)
        {
            WidgetType* pExpected = sub_0000000140CAB6C0();
            for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
            {
                if (pType == pExpected)
                    return pChild;
            }
        }
    }
    return nullptr;
}

// Whether the widget is the one of that name in the UI, when that one has the expected type.
// 0x0000000140CADCB0
bool sub_0000000140CADCB0(Widget* pWidget)
{
    return pWidget == FindFocus_140CADCB0();
}
