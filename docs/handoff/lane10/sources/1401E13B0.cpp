struct Settings_077F30
{
    char pad00[0x5C];
    bool bHidden;                           // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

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
struct D2Object140D33A80Strc;
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550
WidgetType* sub_0000000140672D80(); // 0x140672D80
// iblis: differs caller uses return value as WidgetType* while verified declaration is void()

struct Focus_1401E13B0
{
    char pad000[0x190];
    Widget* pFocused;                       // 0x190
};
struct UI
{
    char pad00[0xD0];
    Focus_1401E13B0* pFocus;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline Widget* FindSlot_1401E13B0(Widget* pParent, const char* szName)
{
    Widget* pChild = (Widget*)UI_FindDescendantByName((D2Object140D33A80Strc*)pParent, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140672D80();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

inline bool IsFocused_1401E13B0(Widget* pWidget)
{
    return pWidget && g_0000000141EF6910->pFocus->pFocused == pWidget;
}

inline Widget* FocusedSlot_1401E13B0(Widget* pParent)
{
    Widget* pRight = FindSlot_1401E13B0(pParent, "weaponswap_right_arm");
    Widget* pLeft = FindSlot_1401E13B0(pParent, "weaponswap_left_arm");
    const bool bRight = IsFocused_1401E13B0(pRight);
    const bool bLeft = IsFocused_1401E13B0(pLeft);
    if (!bRight && !bLeft)
        return nullptr;
    return bRight ? pRight : pLeft;
}

// The weapon swap slot that has the focus, the right arm's or the left arm's; none while the setting hides them.
// 0x00000001401E13B0
Widget* sub_00000001401E13B0(Widget* pParent)
{
    Widget* pSlot = nullptr;
    if (!g_0000000141E11688 || g_0000000141E11688->bHidden != true)
        pSlot = FocusedSlot_1401E13B0(pParent);
    return pSlot;
}
