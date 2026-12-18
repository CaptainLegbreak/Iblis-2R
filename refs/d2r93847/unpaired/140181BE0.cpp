// Debug: runs 0x140180A90(9), then hands the "UISwitcher" widget (cast to its widget type, static type getter
// 0x14027D910) and the argument to 0x14027F2B0. Widget cast as in the verified hireables panel (0x1401E78B0).

struct D2WidgetNodeStrc
{
    unsigned char pad0000[0x10];
    D2WidgetNodeStrc* pParent;
};

struct D2WidgetStrc
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);
    virtual D2WidgetNodeStrc* GetNode();
};

struct UISwitcherWidget : D2WidgetStrc
{
};

void sub_0000000140180A90(int nValue);   // 0x0000000140180A90
D2WidgetStrc* sub_0000000140846170(const char* szName);   // 0x0000000140846170
// iblis: differs the widget lookup by name returns the widget pointer; its verified body says int(void*)
D2WidgetNodeStrc* sub_000000014027D910();   // 0x000000014027D910
void sub_000000014027F2B0(UISwitcherWidget* pSwitcher, int nValue);   // 0x000000014027F2B0

template <typename T>
static inline T* WidgetCast(D2WidgetStrc* pWidget, D2WidgetNodeStrc* (*pfGetType)())
{
    if (pWidget)
    {
        D2WidgetNodeStrc* pType = pfGetType();
        for (D2WidgetNodeStrc* pNode = pWidget->GetNode(); pNode; pNode = pNode->pParent)
        {
            if (pNode == pType)
                return static_cast<T*>(pWidget);
        }
    }
    return nullptr;
}

// 0x0000000140181BE0
void sub_0000000140181BE0(int nValue)
{
    sub_0000000140180A90(9);
    sub_000000014027F2B0(WidgetCast<UISwitcherWidget>(sub_0000000140846170("UISwitcher"), sub_000000014027D910), nValue);
}
