#include "D2R/Allocator.h"
#include <string.h>

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140157ED0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140157ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140157ED0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910


inline void Send(Event_140157ED0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140157ED0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

extern void* g_0000000141EDAF98;   // 0x0000000141EDAF98
// iblis: differs the eight open dialog slots, as an array
struct Object_140136FB0;
extern Object_140136FB0* g_0000000141ED9E20;   // 0x0000000141ED9E20
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141F684C8;   // 0x0000000141F684C8
extern void* g_0000000141F684D0;   // 0x0000000141F684D0

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
};
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
bool sub_00000001400A1550(bool bA, bool bB);   // 0x00000001400A1550
void sub_000000014019FF50(bool bValue);   // 0x000000014019FF50
// iblis: differs the argument is a bool (only cl is set)

struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};
extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820
struct Device_00000001401643F0
{
    long long nId;                      // 0x00
    char pad08[0xA0];
};
extern Device_00000001401643F0 g_0000000141E29D10[4];   // 0x0000000141E29D10

unsigned long long sub_0000000140065B10(void* pClock);   // 0x0000000140065B10
struct Head_1415ADA70;
Head_1415ADA70* sub_00000001400891E0();   // 0x00000001400891E0
struct InputEvent_140157ED0
{
    int nType;                              // 0x00
    unsigned int nTimeLow;                  // 0x04
    unsigned int nTimeHigh;                 // 0x08
    int nDevice;                            // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    void* p28;                              // 0x28
    void* p30;                              // 0x30
};
unsigned char sub_0000000140089480(Head_1415ADA70* pHead, int nType, InputEvent_140157ED0* pEvent);   // 0x0000000140089480

__forceinline int FindDevice_140157ED0(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141E29D10[i].nId == nDeviceId)
            return i;
    }
    return -1;
}

__forceinline void PostMenuButton_140157ED0()
{
    InputEvent_140157ED0 tInput;
    tInput.nType = 0x10019;
    tInput.n24 = 0;
    tInput.n14 = 0;
    tInput.n18 = 0;
    tInput.n1C = 0;
    tInput.n20 = 0;
    tInput.p30 = nullptr;
    tInput.p28 = nullptr;
    tInput.n10 = 0;
    tInput.nDevice = FindDevice_140157ED0(g_0000000141D1C820[0].nDeviceId);
    unsigned long long nTime = sub_0000000140065B10(g_0000000141F684D0);
    tInput.nTimeLow = (unsigned int)nTime;
    tInput.nTimeHigh = (unsigned int)(nTime >> 32);
    g_0000000141F684C8 = sub_0000000140089480(sub_00000001400891E0(), tInput.nType, &tInput);
}

__forceinline void ClosePauseMenu_140157ED0()
{
    auto nManager = sub_00000001400649B0("ausePanelMessage", 0xaf640d4c86023fcfull);
    auto nEvent = sub_00000001400649B0("lose", 0xaf63fe4c86022652ull);
    Event_140157ED0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    Send(&tEvent);
}

__forceinline void SendSwitcher_140157ED0(const char* pAction, unsigned long long nSeed)
{
    auto nAction = sub_00000001400649B0(pAction, nSeed);
    auto nTarget = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Event_140157ED0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "UISwitcher", sizeof("UISwitcher"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

// The escape key: does nothing while a dialog is up; closes the pause menu when it is open; otherwise, in controller
// mode, toggles the UI switcher, and with keyboard and mouse it opens the game menu or (after switching to controller
// mode) posts a menu button press.
// 0x0000000140157ED0
void sub_0000000140157ED0()
{
    if (((void**)&g_0000000141EDAF98)[0] || ((void**)&g_0000000141EDAF98)[1] || ((void**)&g_0000000141EDAF98)[2] || ((void**)&g_0000000141EDAF98)[3]
        || ((void**)&g_0000000141EDAF98)[4] || ((void**)&g_0000000141EDAF98)[5] || ((void**)&g_0000000141EDAF98)[6] || ((void**)&g_0000000141EDAF98)[7]
        || g_0000000141ED9E20)
        return;
    if (sub_00000001400A03E0(9))
    {
        ClosePauseMenu_140157ED0();
        return;
    }
    bool bClosed = sub_00000001400A1550(false, true);
    if (!g_0000000141EBE4B7)
    {
        if (bClosed)
            return;
        sub_000000014019FF50(true);
        if (!g_0000000141EBE4B7)
            return;
        PostMenuButton_140157ED0();
        return;
    }
    UI* pUI = g_0000000141EF6910;
    const char* pAction;
    unsigned long long nSeed;
    Widget* pSwitcher = pUI ? sub_000000014068FC60(pUI, "UISwitcher") : nullptr;
    if (pSwitcher && pSwitcher->visible)
    {
        nSeed = 0xaf63fe4c86022652ull;
        pAction = "losePanel";
    }
    else
    {
        nSeed = 0xaf64024c86022d1eull;
        pAction = "penPanel";
    }
    SendSwitcher_140157ED0(pAction, nSeed);
}
