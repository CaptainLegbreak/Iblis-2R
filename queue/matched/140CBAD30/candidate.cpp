extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

struct Initializer_0000000140CBAD30
{
    Initializer_0000000140CBAD30()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC

struct State_14013FD80
{
    char unk0x00[0x48];
    bool bDirty;                                // 0x48
};
void* sub_000000014013FD80();   // 0x000000014013FD80
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0
void sub_000000014015BEE0(int nMode, bool bFlag);   // 0x000000014015BEE0

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetEnabled(bool bEnabled);
    virtual void SetVisible(bool bVisible);
    char unk0x08[0x48];
    bool active;                                // 0x50
    bool visible;                               // 0x51
    char unk0x52[6];
    Widget** begin;                             // 0x58
    unsigned long long count;                   // 0x60
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
Widget* sub_0000000140CAA000();   // 0x0000000140CAA000
void sub_0000000140CD25B0(Widget* pWidget, int nMode);   // 0x0000000140CD25B0
struct Panel_140CBBC90;
void sub_0000000140CBBC90(Panel_140CBBC90* pThis, int nPanel);   // 0x0000000140CBBC90

struct Screen_140CBAD30 : Widget
{
    char unk0x68[0x168 - 0x68];
    bool bOpened;                               // 0x168
};

// Screen opening: refreshes its visible children, marks the shared state dirty, clears the local player's slot flag,
// shows the background unless the UI switcher is up, resets the side panel, clears the in-game mouse flags, takes a
// reference on the shared slots the first time, then shows panel 0.
// 0x0000000140CBAD30
void sub_0000000140CBAD30(Screen_140CBAD30* pScreen)
{
    Widget** ppEnd = pScreen->begin + pScreen->count;
    for (Widget** ppChild = pScreen->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Refresh();
    }
    State_14013FD80* pState = (State_14013FD80*)sub_000000014013FD80();
    if (!pState->bDirty)
        pState->bDirty = true;
    unsigned int nPlayer = g_PlayerIndex;
    g_0000000141E12221[nPlayer].bActive = 0;
    sub_00000001401073B0(nPlayer);
    Widget* pBackground = (Widget*)((void*)UI_FindDescendantByName((Object_0000000140667550*)((D2Object140D33A80Strc*)pScreen), "Background"));
    if (pBackground)
    {
        Widget* pSwitcher;
        bool bShow = !(g_0000000141EF6910 && (pSwitcher = sub_000000014068FC60(g_0000000141EF6910, "UISwitcher")) && pSwitcher->visible);
        pBackground->SetEnabled(bShow);
        pBackground->SetVisible(bShow);
    }
    Widget* pSide = sub_0000000140CAA000();
    if (pSide)
        sub_0000000140CD25B0(pSide, 0);
    if (g_0000000141EBE4B7)
    {
        g_0000000141EDADCD = 0;
        g_0000000141EDADCC = false;
    }
    if (!pScreen->bOpened)
    {
        sub_000000014015BEE0(0, true);
        static Initializer_0000000140CBAD30 s_tInit;
        ++*(int*)g_0000000141F8A0E0;
        pScreen->bOpened = true;
    }
    sub_0000000140CBBC90((Panel_140CBBC90*)pScreen, 0);
}
