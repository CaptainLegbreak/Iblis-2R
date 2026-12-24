// iblis: std:c++17
// The options panel becomes active: makes sure the settings are loaded, shows the "ConfirmLegend" line only with a
// controller, takes a hold on the input and activates the visible children.
struct UI
{
    char pad0[0xB9];
    bool bEnabled;                             // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char bReady;                            // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
void sub_0000000140C3B6D0();   // 0x0000000140C3B6D0
int sub_0000000140060900(int bMissing);   // 0x0000000140060900
// iblis: differs its caller here sets ecx to whether the settings are missing
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Widget;
struct WidgetVtbl_140C3B2B0
{
    void* apfn00[6];
    void (*OnActivate)(Widget* pThis);                  // 0x30
    void* apfn38[2];
    void (*SetVisible)(Widget* pThis, bool bVisible);   // 0x48
    void (*SetEnabled)(Widget* pThis, bool bEnabled);   // 0x50
};
struct Widget
{
    WidgetVtbl_140C3B2B0* pVtbl;            // 0x00
    char pad8[0x50 - 8];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Initializer_140C3B2B0
{
    Initializer_140C3B2B0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

inline bool IsBusy_140C3B2B0()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// 0x0000000140C3B2B0
void sub_0000000140C3B2B0(Widget* pPanel)
{
    if (!IsBusy_140C3B2B0())
    {
        sub_0000000140C3B6D0();
        sub_0000000140060900(g_0000000141D22448 ? g_0000000141D22448->bReady != 1 : 1);
    }
    Widget* pLegend = UI_FindDescendantByName(pPanel, "ConfirmLegend");
    if (pLegend)
    {
        pLegend->pVtbl->SetVisible(pLegend, g_0000000141DCF25F);
        pLegend->pVtbl->SetEnabled(pLegend, g_0000000141DCF25F != 0);
    }
    static Initializer_140C3B2B0 s_tInit;
    ++*(int*)g_0000000141E9ACD0;
    if (g_0000000141DCF25F)
        sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pPanel));
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->pVtbl->OnActivate(pChild);
}
