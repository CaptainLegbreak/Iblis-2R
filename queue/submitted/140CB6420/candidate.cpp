// iblis: std:c++17
// The options panel becomes active: makes sure the settings are loaded, shows the "ConfirmLegend" line only with a
// controller, takes a hold on the input and activates the visible children.
struct UI
{
    char pad0[0xB9];
    bool bEnabled;                             // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char bReady;                            // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
void sub_0000000140CB6850();   // 0x0000000140CB6850
int sub_0000000140065800(int bMissing);   // 0x0000000140065800
// iblis: differs its caller here sets ecx to whether the settings are missing
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Widget;
struct WidgetVtbl_140CB6420
{
    void* apfn00[6];
    void (*OnActivate)(Widget* pThis);                  // 0x30
    void* apfn38[2];
    void (*SetVisible)(Widget* pThis, bool bVisible);   // 0x48
    void (*SetEnabled)(Widget* pThis, bool bEnabled);   // 0x50
};
struct Widget
{
    WidgetVtbl_140CB6420* pVtbl;            // 0x00
    char pad8[0x50 - 8];
    bool active;                            // 0x50
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_140CB6420
{
    Initializer_140CB6420()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

inline bool IsBusy_140CB6420()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// 0x0000000140CB6420
void sub_0000000140CB6420(Widget* pPanel)
{
    if (!IsBusy_140CB6420())
    {
        sub_0000000140CB6850();
        sub_0000000140065800(g_0000000141E11688 ? g_0000000141E11688->bReady != 1 : 1);
    }
    Widget* pLegend = UI_FindDescendantByName(pPanel, "ConfirmLegend");
    if (pLegend)
    {
        pLegend->pVtbl->SetVisible(pLegend, g_0000000141EBE4B7);
        pLegend->pVtbl->SetEnabled(pLegend, g_0000000141EBE4B7 != 0);
    }
    static Initializer_140CB6420 s_tInit;
    ++*(int*)g_0000000141F8A0E0;
    if (g_0000000141EBE4B7)
        sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel));
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->pVtbl->OnActivate(pChild);
}
