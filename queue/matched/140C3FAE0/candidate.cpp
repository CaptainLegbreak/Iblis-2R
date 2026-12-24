extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Initializer_0000000140C3FAE0
{
    Initializer_0000000140C3FAE0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C

struct State_14011A940
{
    char unk0x00[0x48];
    bool bDirty;                                // 0x48
};
void* sub_000000014011A940();   // 0x000000014011A940
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
void sub_0000000140130EC0(int nMode, bool bFlag);   // 0x0000000140130EC0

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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
Widget* sub_0000000140C2E410();   // 0x0000000140C2E410
void sub_0000000140C57330(Widget* pWidget, int nMode);   // 0x0000000140C57330
struct Panel_140C409E0;
void sub_0000000140C409E0(Panel_140C409E0* pThis, int nPanel);   // 0x0000000140C409E0

struct Screen_140C3FAE0 : Widget
{
    char unk0x68[0x168 - 0x68];
    bool bOpened;                               // 0x168
};

// Screen opening: refreshes its visible children, marks the shared state dirty, clears the local player's slot flag,
// shows the background unless the UI switcher is up, resets the side panel, clears the in-game mouse flags, takes a
// reference on the shared slots the first time, then shows panel 0.
// 0x0000000140C3FAE0
void sub_0000000140C3FAE0(Screen_140C3FAE0* pScreen)
{
    Widget** ppEnd = pScreen->begin + pScreen->count;
    for (Widget** ppChild = pScreen->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Refresh();
    }
    State_14011A940* pState = (State_14011A940*)sub_000000014011A940();
    if (!pState->bDirty)
        pState->bDirty = true;
    unsigned int nPlayer = g_PlayerIndex;
    g_0000000141D22FE1[nPlayer].bActive = 0;
    sub_00000001400E98D0(nPlayer);
    Widget* pBackground = (Widget*)((void*)UI_FindDescendantByName((Object_00000001405F7C10*)((D2Object140CB0CD0Strc*)pScreen), "Background"));
    if (pBackground)
    {
        Widget* pSwitcher;
        bool bShow = !(g_0000000141E076A8 && (pSwitcher = sub_0000000140620140(g_0000000141E076A8, "UISwitcher")) && pSwitcher->visible);
        pBackground->SetEnabled(bShow);
        pBackground->SetVisible(bShow);
    }
    Widget* pSide = sub_0000000140C2E410();
    if (pSide)
        sub_0000000140C57330(pSide, 0);
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBB2D = 0;
        g_0000000141DEBB2C = false;
    }
    if (!pScreen->bOpened)
    {
        sub_0000000140130EC0(0, true);
        static Initializer_0000000140C3FAE0 s_tInit;
        ++*(int*)g_0000000141E9ACD0;
        pScreen->bOpened = true;
    }
    sub_0000000140C409E0((Panel_140C409E0*)pScreen, 0);
}
