#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1401E3A20
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1401E3A20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401E3A20* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_1401E3A20* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1401E3A20*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();
    char unk0x08[0x48];
    bool active;                                // 0x50
    char unk0x51[7];
    Widget** begin;                             // 0x58
    unsigned long long count;                   // 0x60
};
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
void sub_00000001401E4070(Widget* root, Unit* unit);   // 0x00000001401E4070
void sub_00000001401E47E0(Widget* root, bool enabled);   // 0x00000001401E47E0
void sub_0000000140090750(int, int);   // 0x0000000140090750
Widget* sub_0000000140156960();   // 0x0000000140156960
struct Options_140156960 : Widget
{
    char unk0x68[0x438 - 0x68];
    int nTab;                                   // 0x438
};
void sub_0000000140156130(Widget* root, int value);   // 0x0000000140156130
void sub_0000000140155DA0(Widget* root);   // 0x0000000140155DA0
struct Panel_140155B90;
void sub_0000000140155B90(Panel_140155B90* pThis, int nId);   // 0x0000000140155B90
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
struct Object_1401E3F80;
void sub_00000001401E3F80(Object_1401E3F80* pObject);   // 0x00000001401E3F80

// Opening the character screen: resets the screen state and the local player's slot flag, shows the player, and in
// game closes the controller overlay, refreshes the options prompts, focuses the screen; then refreshes its children.
// 0x00000001401E3A20
void sub_00000001401E3A20(Widget* pScreen)
{
    g_00000001418E5488 = 0x10;
    g_00000001418E518C = 0x10;
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141DCF2EF = 0;
    unsigned int nPlayer = g_PlayerIndex;
    g_0000000141D22FE1[nPlayer].bActive = 0;
    sub_00000001400E98D0(nPlayer);
    sub_00000001401E4070(pScreen, sub_000000014006B290(g_PlayerIndex));
    sub_00000001401E47E0(pScreen, false);
    sub_0000000140090750(1, 0);
    if (g_0000000141DCF25F)
    {
        auto nAction = HashName("OpenPanel");
        auto nTarget = HashName("PanelManager");
        Event_1401E3A20 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "ControllerOverlay", sizeof("ControllerOverlay"));
        tEvent.bFlag = true;
        Send(&tEvent);
        Options_140156960* pOptions = (Options_140156960*)sub_0000000140156960();
        if (pOptions)
        {
            sub_0000000140156130(pOptions, pOptions->nTab);
            sub_0000000140155DA0(pOptions);
            sub_0000000140155B90((Panel_140155B90*)pOptions, 0x19);
            sub_0000000140155B90((Panel_140155B90*)pOptions, 1);
        }
        sub_00000001405FECC0((Object_140C4D2B0*)pScreen);
        sub_00000001401E3F80((Object_1401E3F80*)pScreen);
    }
    Widget** ppEnd = pScreen->begin + pScreen->count;
    for (Widget** ppChild = pScreen->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Refresh();
    }
}
