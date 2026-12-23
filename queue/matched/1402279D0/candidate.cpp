#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1402279D0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_1402279D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1402279D0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_1402279D0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_1402279D0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_00000001419D4468;   // 0x00000001419D4468
extern int g_00000001419D416C;   // 0x00000001419D416C
extern int g_0000000141EC1650;   // 0x0000000141EC1650
extern int g_0000000141EC1648;   // 0x0000000141EC1648
extern char g_0000000141EBE5C6;   // 0x0000000141EBE5C6
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7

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
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0
void sub_0000000140228030(Widget* root, Unit* unit);   // 0x0000000140228030
void sub_00000001402287F0(Widget* root, bool enabled);   // 0x00000001402287F0
void sub_00000001400A0E00(int, int);   // 0x00000001400A0E00
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
struct Options_14018B0C0 : Widget
{
    char unk0x68[0x438 - 0x68];
    int nTab;                                   // 0x438
};
void sub_000000014018A890(Widget* root, int value);   // 0x000000014018A890
void sub_000000014018A500(Widget* root);   // 0x000000014018A500
struct Panel_14018A2F0;
void sub_000000014018A2F0(Panel_14018A2F0* pThis, int nId);   // 0x000000014018A2F0
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
struct Object_140227F40;
void sub_0000000140227F40(Object_140227F40* pObject);   // 0x0000000140227F40

// Opening the character screen: resets the screen state and the local player's slot flag, shows the player, and in
// game closes the controller overlay, refreshes the options prompts, focuses the screen; then refreshes its children.
// 0x00000001402279D0
void sub_00000001402279D0(Widget* pScreen)
{
    g_00000001419D4468 = 0x10;
    g_00000001419D416C = 0x10;
    g_0000000141EC1650 = 0;
    g_0000000141EC1648 = 0;
    g_0000000141EBE5C6 = 0;
    g_0000000141EBE5C7 = 0;
    unsigned int nPlayer = g_PlayerIndex;
    g_0000000141E12221[nPlayer].bActive = 0;
    sub_00000001401073B0(nPlayer);
    sub_0000000140228030(pScreen, sub_0000000140073B10(g_PlayerIndex));
    sub_00000001402287F0(pScreen, false);
    sub_00000001400A0E00(1, 0);
    if (g_0000000141EBE4B7)
    {
        auto nAction = HashName("OpenPanel");
        auto nTarget = HashName("PanelManager");
        Event_1402279D0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "ControllerOverlay", sizeof("ControllerOverlay"));
        tEvent.bFlag = true;
        Send(&tEvent);
        Options_14018B0C0* pOptions = (Options_14018B0C0*)sub_000000014018B0C0();
        if (pOptions)
        {
            sub_000000014018A890(pOptions, pOptions->nTab);
            sub_000000014018A500(pOptions);
            sub_000000014018A2F0((Panel_14018A2F0*)pOptions, 0x19);
            sub_000000014018A2F0((Panel_14018A2F0*)pOptions, 1);
        }
        sub_000000014066E600((Object_140CC84C0*)pScreen);
        sub_0000000140227F40((Object_140227F40*)pScreen);
    }
    Widget** ppEnd = pScreen->begin + pScreen->count;
    for (Widget** ppChild = pScreen->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Refresh();
    }
}
