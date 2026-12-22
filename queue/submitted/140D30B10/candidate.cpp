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
extern const char g_0000000141741100[]; // 0x141741100
struct UI;
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
WidgetType* sub_0000000140D2E510(); // 0x140D2E510
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

inline Widget* FindFocus_140D30B10()
{
    if (g_0000000141EF6910)
    {
        Widget* pChild = sub_000000014068FC60(g_0000000141EF6910, g_0000000141741100);
        if (pChild)
        {
            WidgetType* pExpected = sub_0000000140D2E510();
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
// 0x0000000140D30B10
bool sub_0000000140D30B10(Widget* pWidget)
{
    return pWidget == FindFocus_140D30B10();
}
