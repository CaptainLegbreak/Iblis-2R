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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the root and the found child are widgets here, whose type chain is walked
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014021EF60();   // 0x000000014021EF60
WidgetType* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs returns the tab bar's widget type, compared with the found child's types

template <class T>
inline T* As(Widget* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return static_cast<T*>(pWidget);
    }
    return nullptr;
}

struct Grid_1401E6190 : Widget
{
    char pad008[0x5C4 - 0x08];
    int nColumns;                           // 0x5C4
    int nRows;                              // 0x5C8
    char pad5CC[4];
    void* pSource;                          // 0x5D0
    char pad5D8[0x630 - 0x5D8];
    unsigned char nTab;                     // 0x630
};

struct Tabs_1401E6190 : Widget
{
    char pad008[0xDC4 - 0x08];
    unsigned char nSelected;                // 0xDC4
};

struct Layout_1401E6190
{
    int nRows;                              // 0x00
    int n04;
    int nColumns;                           // 0x08
};

// Sets the panel's "grid" child up from the layout (any column count and 6 rows without one) and the source, then
// copies the selected tab of its "tabs" child into it.
// 0x00000001401E6190
void sub_00000001401E6190(Widget* pRoot, const Layout_1401E6190* pLayout, void* pSource)
{
    Widget* pWidget = UI_FindDescendantByName(pRoot, "grid");
    if (!pWidget)
        return;
    Grid_1401E6190* pGrid = As<Grid_1401E6190>(pWidget, reinterpret_cast<WidgetType*>(sub_000000014021EF60()));
    if (!pGrid)
        return;
    if (pLayout)
    {
        pGrid->nColumns = pLayout->nColumns;
        pGrid->nRows = pLayout->nRows;
    }
    else
    {
        pGrid->nColumns = -1;
        pGrid->nRows = 6;
    }
    pGrid->pSource = pSource;
    pWidget = UI_FindDescendantByName(pRoot, "tabs");
    if (!pWidget)
        return;
    Tabs_1401E6190* pTabs = As<Tabs_1401E6190>(pWidget, sub_0000000140668440());
    if (!pTabs)
        return;
    pGrid->nTab = pTabs->nSelected;
}
