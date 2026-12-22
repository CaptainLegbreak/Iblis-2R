union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
__forceinline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs this caller compares the returned type with the widget's type chain
EnumType_000000014014D5A0* sub_0000000140CF3040();   // 0x0000000140CF3040

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetVisible(bool bVisible);
    virtual EnumType_000000014014D5A0* GetType();
    char unk0x08[0x48];
    bool active;                                // 0x50
    bool visible;                               // 0x51
    char unk0x52[6];
    Widget** begin;                             // 0x58
    unsigned long long count;                   // 0x60
};
struct Control : Widget
{
    char unk0x68[0x57A - 0x68];
    bool inactive;                             // 0x57A
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
bool sub_000000014015A330();   // 0x000000014015A330
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_0000000140CF3A20(Widget* pPanel, bool bValue);   // 0x0000000140CF3A20

struct UI
{
    char pad0[0xB9];
    bool bEnabled;                              // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

struct CustomPanel_140D07960 : Widget
{
    char unk0x68[0x198 - 0x68];
    unsigned long long nHideAt;                 // 0x198
    Widget* pToast;                             // 0x1A0
    char unk0x1A8[2];
    bool bChanged;                              // 0x1AA
};

__forceinline bool IsA_140D07960(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// Per-frame update of the custom settings panel: hides its toast once due, enables the delete button only when a
// custom entry can be deleted, tells the settings panel whether something changed (controller mode), then updates
// the active children.
// 0x0000000140D07960
void sub_0000000140D07960(CustomPanel_140D07960* pPanel)
{
    if (pPanel->pToast && pPanel->pToast->visible && TIME_GetNanoseconds() >= pPanel->nHideAt)
        pPanel->pToast->SetVisible(false);
    Control* pDelete = (Control*)UI_FindDescendantByName(pPanel, "DeleteCustomButton");
    if (pDelete && IsA_140D07960(pDelete, sub_000000014066C0A0()))
    {
        if (sub_000000014015A330() && pDelete->inactive)
        {
            pDelete->inactive = false;
            sub_000000014066E0F0(pDelete);
        }
        else if (!sub_000000014015A330() && !pDelete->inactive)
        {
            pDelete->inactive = true;
            sub_000000014066E050(pDelete);
        }
    }
    bool bEnabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (bEnabled && g_0000000141EF6910)
    {
        Widget* pSettings = sub_000000014068FC60(g_0000000141EF6910, "SettingsPanel");
        if (pSettings && IsA_140D07960(pSettings, sub_0000000140CF3040()))
            sub_0000000140CF3A20(pSettings, pPanel->bChanged);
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
