// ProcessGameLoadBVT.cpp: when 0x140077D80 holds, runs 0x140180A90(1); otherwise presses the character select
// panel's "DeleteCharacter" button (cast to its widget type, static type getter 0x14086F0B0; virtual slot 24).
// Widget cast as in the verified hireables panel (0x1401E78B0).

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
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual void vfB0();
    virtual void vfB8();
    virtual void Press();
};

struct ButtonWidget : D2WidgetStrc
{
};

bool sub_0000000140077D80();   // 0x0000000140077D80
void sub_0000000140180A90(int nValue);   // 0x0000000140180A90
D2WidgetStrc* sub_0000000140846170(const char* szName);   // 0x0000000140846170
// iblis: differs the widget lookup by name returns the widget pointer; its verified body says int(void*)
D2WidgetStrc* sub_0000000140855C90(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140855C90
// iblis: differs the child lookup takes and returns D2UI widgets (the result is cast with the widget type walk)
D2WidgetNodeStrc* sub_000000014086F0B0();   // 0x000000014086F0B0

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

// 0x000000014024E8B0
void sub_000000014024E8B0()
{
    if (sub_0000000140077D80())
    {
        sub_0000000140180A90(1);
        return;
    }

    D2WidgetStrc* pPanel = sub_0000000140846170("CharacterSelectPanel");
    ButtonWidget* pButton = WidgetCast<ButtonWidget>(sub_0000000140855C90(pPanel, "DeleteCharacter"), sub_000000014086F0B0);
    pButton->Press();
}
