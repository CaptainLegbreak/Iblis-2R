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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001405FC540(); // 0x1405FC540
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct Button_140C7EFB0
{
    char pad00[0x51];
    bool b51;                               // 0x51
};
struct Panel_140C7EFB0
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
    Button_140C7EFB0* pButton;              // 0xAC0
};

inline Widget* CastImage_140C7EFB0(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType* pExpected = sub_00000001405FC540();
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

// Picks the frame of the gem image.
// 0x0000000140C7EFB0
void sub_0000000140C7EFB0(Panel_140C7EFB0* pThis)
{
    Widget* pGem = CastImage_140C7EFB0((Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)pThis), "Gem")));
    if (!pGem)
        return;
    if (pThis->pButton->b51 || (pThis->bAB0 && pThis->nFrame == pThis->nEmptyFrame))
        pGem->value = 0x1B;
    else if (pThis->bAB0 && pThis->nFrame == pThis->nHoverFrame)
        pGem->value = pThis->nReplacement;
    else
        pGem->value = pThis->nFrame;
}
