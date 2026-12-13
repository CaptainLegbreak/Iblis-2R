// Whether the given widget is the ladder panel: finds "LadderPanel" and checks that it is of the ladder panel's type.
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
WidgetType* sub_0000000140D2E510(); // 0x140D2E510
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140D30B10
bool sub_0000000140D30B10(Widget* pWidget)
{
    Widget* pPanel = nullptr;
    if (g_0000000141EF6910 && (pPanel = sub_000000014068FC60(g_0000000141EF6910, "LadderPanel")) != nullptr)
    {
        WidgetType* expected = sub_0000000140D2E510();
        WidgetType* type = pPanel->type();
        while (type != expected)
        {
            if (!type || !(type = type->parent))
            {
                pPanel = nullptr;
                break;
            }
        }
    }
    return pWidget == pPanel;
}
