struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void Update(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual void SetActive(bool bActive);    // 0x48
    virtual void SetVisible(bool bVisible);  // 0x50
    virtual WidgetType* GetType();           // 0x58
    char unk0x08[0x48];
    bool active;                            // 0x50
    char unk0x51[7];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
WidgetType* sub_00000001406034D0();   // 0x00000001406034D0
struct Widget_140C7B4D0;
Widget_140C7B4D0* sub_0000000140C7B4D0(Widget_140C7B4D0* root);   // 0x0000000140C7B4D0

struct Color_140664130
{
    int r, g, b, a;
};
struct ColorSet_140664130
{
    char pad000[0x188];
    Color_140664130 aColors[13];            // 0x188
};
struct Focus_140C87FC0
{
    char unk0x000[0x178];
    Widget* pFocused;                       // 0x178
};
struct UI
{
    char unknown00[0xB8];
    bool pending, bEnabled;                 // 0xB8
    char padBA[0xC8 - 0xBA];
    ColorSet_140664130* pColors;            // 0xC8
    Focus_140C87FC0* pFocus;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
struct Rgb_140664130
{
    unsigned char r, g, b;
};
extern const Rgb_140664130 g_0000000141C817C8[13];   // 0x0000000141C817C8

struct Text_140C87FC0 : Widget
{
    char unk0x68[0xBC - 0x68];
    Color_140664130 tColor;                 // 0xBC
};

inline bool IsHd()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}
// The colour of a text colour index below 13, opaque.
__forceinline Color_140664130 GetColor_140C87FC0(bool bFocus)
{
    unsigned char g = 0, r = 0, b = 0;
    const bool bHd = IsHd();
    if (bHd)
    {
        auto c = g_0000000141E076A8->pColors->aColors[bFocus ? 3 : 0];
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    else
    {
        const Rgb_140664130 c = g_0000000141C817C8[bFocus ? 3 : 0];
        r = c.r;
        g = c.g;
        b = c.b;
    }
    Color_140664130 tResult;
    tResult.r = r;
    tResult.g = g;
    tResult.b = b;
    tResult.a = 0xFF;
    return tResult;
}

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsButton_140C87FC0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001406034D0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}

// Per-frame update: colours the cancel button's text by whether the button has the focus, then updates the active
// children.
// 0x0000000140C87FC0
void sub_0000000140C87FC0(Widget* pPanel)
{
    Widget* pCancel = AsButton_140C87FC0(UI_FindDescendantByName(pPanel, "CancelButton"));
    if (pCancel)
    {
        Text_140C87FC0* pText = (Text_140C87FC0*)sub_0000000140C7B4D0((Widget_140C7B4D0*)pCancel);
        if (pText)
            pText->tColor = GetColor_140C87FC0(g_0000000141E076A8->pFocus->pFocused == pCancel);
    }
    if (pPanel->active)
    {
        Widget** ppEnd = pPanel->begin + pPanel->count;
        for (Widget** ppChild = pPanel->begin; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->active)
                (*ppChild)->Update();
        }
    }
}
