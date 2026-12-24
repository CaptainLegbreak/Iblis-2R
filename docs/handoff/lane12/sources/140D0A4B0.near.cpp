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
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
WidgetType* sub_0000000140672D80();   // 0x0000000140672D80
struct Widget_140CFE2D0;
Widget_140CFE2D0* sub_0000000140CFE2D0(Widget_140CFE2D0* root);   // 0x0000000140CFE2D0

struct Color_1406D3D60
{
    int r, g, b, a;
};
struct ColorSet_1406D3D60
{
    char pad000[0x188];
    Color_1406D3D60 aColors[13];            // 0x188
};
struct Focus_140D0A4B0
{
    char unk0x000[0x178];
    Widget* pFocused;                       // 0x178
};
struct UI
{
    char unknown00[0xB8];
    bool pending, bEnabled;                 // 0xB8
    char padBA[0xC8 - 0xBA];
    ColorSet_1406D3D60* pColors;            // 0xC8
    Focus_140D0A4B0* pFocus;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
struct Rgb_1406D3D60
{
    unsigned char r, g, b;
};
extern const Rgb_1406D3D60 g_0000000141D709D8[13];   // 0x0000000141D709D8

struct Text_140D0A4B0 : Widget
{
    char unk0x68[0xBC - 0x68];
    Color_1406D3D60 tColor;                 // 0xBC
};

inline bool IsHd()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}
// The colour of a text colour index below 13, opaque.
__forceinline Color_1406D3D60 GetColor_140D0A4B0(bool bFocus)
{
    unsigned char g = 0, r = 0, b = 0;
    const bool bHd = IsHd();
    if (bHd)
    {
        auto c = g_0000000141EF6910->pColors->aColors[bFocus ? 3 : 0];
        r = (unsigned char)c.r;
        g = (unsigned char)c.g;
        b = (unsigned char)c.b;
    }
    else
    {
        const Rgb_1406D3D60 c = g_0000000141D709D8[bFocus ? 3 : 0];
        r = c.r;
        g = c.g;
        b = c.b;
    }
    Color_1406D3D60 tResult;
    tResult.r = r;
    tResult.g = g;
    tResult.b = b;
    tResult.a = 0xFF;
    return tResult;
}

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsButton_140D0A4B0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_0000000140672D80();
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
// 0x0000000140D0A4B0
void sub_0000000140D0A4B0(Widget* pPanel)
{
    Widget* pCancel = AsButton_140D0A4B0(UI_FindDescendantByName(pPanel, "CancelButton"));
    if (pCancel)
    {
        Text_140D0A4B0* pText = (Text_140D0A4B0*)sub_0000000140CFE2D0((Widget_140CFE2D0*)pCancel);
        if (pText)
            pText->tColor = GetColor_140D0A4B0(g_0000000141EF6910->pFocus->pFocused == pCancel);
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
