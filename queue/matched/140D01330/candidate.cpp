struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;                     // 0x10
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
    unsigned char reserved[136];
    int value;                              // 0x90
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014066BE80(); // 0x14066BE80
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct Button_140D01330
{
    char pad00[0x51];
    bool b51;                               // 0x51
};
struct Panel_140D01330
{
    char pad000[0x610];
    int nFrame;                             // 0x610
    char pad614[0xA9C - 0x614];
    int nHoverFrame;                        // 0xA9C
    int nReplacement;                       // 0xAA0
    int nEmptyFrame;                        // 0xAA4
    char padAA8[8];
    bool bAB0;                              // 0xAB0
    char padAB1[0xF];
    Button_140D01330* pButton;              // 0xAC0
};

inline Widget* CastImage_140D01330(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType* pExpected = sub_000000014066BE80();
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

// Picks the frame of the gem image.
// 0x0000000140D01330
void sub_0000000140D01330(Panel_140D01330* pThis)
{
    Widget* pGem = CastImage_140D01330((Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)pThis), "Gem")));
    if (!pGem)
        return;
    if (pThis->pButton->b51 || (pThis->bAB0 && pThis->nFrame == pThis->nEmptyFrame))
        pGem->value = 0x1B;
    else if (pThis->bAB0 && pThis->nFrame == pThis->nHoverFrame)
        pGem->value = pThis->nReplacement;
    else
        pGem->value = pThis->nFrame;
}
