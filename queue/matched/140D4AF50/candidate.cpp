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
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void SetFocusable(bool bValue) = 0;
};
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_0000000140681A50(); // 0x140681A50
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
WidgetType* sub_000000014066C0A0(); // 0x14066C0A0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct Control;
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
void sub_0000000140675870();   // 0x0000000140675870
// iblis: differs the panel is still passed on in rcx here
void sub_0000000140686CC0(char* pThis, bool bValue);   // 0x0000000140686CC0
// iblis: differs this caller sets only dl

struct Button_140D4AF50
{
    unsigned char reserved[0x57A];
    bool bDisabled;                 // 0x57A
};

struct Panel_140D4AF50 : Widget
{
    unsigned char reserved[0x1A0 - sizeof(Widget)];
    Widget* pRenameInput;           // 0x1A0
    Widget* pConfirmButton;         // 0x1A8
};

// Finds a descendant by name and returns it only if it is of the given type.
template <WidgetType* (*pfnType)()>
static inline Widget* FindTyped_140D4AF50(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pExpected = pfnType();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// Looks up the rename panel's input and confirm button, focuses the input and starts with the button disabled.
// 0x140D4AF50
void sub_0000000140D4AF50(Panel_140D4AF50* pThis)
{
    pThis->pRenameInput = FindTyped_140D4AF50<sub_0000000140681A50>(pThis, "RenameInput");
    pThis->pConfirmButton = FindTyped_140D4AF50<sub_000000014066C0A0>(pThis, "ConfirmButton");
    pThis->pRenameInput->SetFocusable(true);
    sub_0000000140686CC0((char*)pThis->pRenameInput, true);
    Button_140D4AF50* pButton = (Button_140D4AF50*)pThis->pConfirmButton;
    pButton->bDisabled = true;
    sub_000000014066E050((Control*)pButton);
    ((void (*)(Panel_140D4AF50*))sub_0000000140675870)(pThis);
}
