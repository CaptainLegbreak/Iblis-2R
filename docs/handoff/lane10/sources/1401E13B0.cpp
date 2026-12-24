struct Settings_077F30
{
    char pad00[0x5C];
    bool bHidden;                           // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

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
struct D2Object140CB0CD0Strc;
void* UI_FindDescendantByName(D2Object140CB0CD0Strc*, const char*);   // 0x00000001405F7C10
WidgetType* sub_00000001406034D0(); // 0x1406034D0
// iblis: differs caller uses return value as WidgetType* while verified declaration is void()

struct Focus_14019EB30
{
    char pad000[0x190];
    Widget* pFocused;                       // 0x190
};
struct UI
{
    char pad00[0xD0];
    Focus_14019EB30* pFocus;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline Widget* FindSlot_14019EB30(Widget* pParent, const char* szName)
{
    Widget* pChild = (Widget*)UI_FindDescendantByName((D2Object140CB0CD0Strc*)pParent, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_00000001406034D0();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

inline bool IsFocused_14019EB30(Widget* pWidget)
{
    return pWidget && g_0000000141E076A8->pFocus->pFocused == pWidget;
}

inline Widget* FocusedSlot_14019EB30(Widget* pParent)
{
    Widget* pRight = FindSlot_14019EB30(pParent, "weaponswap_right_arm");
    Widget* pLeft = FindSlot_14019EB30(pParent, "weaponswap_left_arm");
    const bool bRight = IsFocused_14019EB30(pRight);
    const bool bLeft = IsFocused_14019EB30(pLeft);
    if (!bRight && !bLeft)
        return nullptr;
    return bRight ? pRight : pLeft;
}

// The weapon swap slot that has the focus, the right arm's or the left arm's; none while the setting hides them.
// 0x000000014019EB30
Widget* sub_000000014019EB30(Widget* pParent)
{
    Widget* pSlot = nullptr;
    if (!g_0000000141D22448 || g_0000000141D22448->bHidden != true)
        pSlot = FocusedSlot_14019EB30(pParent);
    return pSlot;
}
