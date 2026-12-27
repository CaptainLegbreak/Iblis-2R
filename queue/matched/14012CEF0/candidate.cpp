#include "D2R/Allocator.h"
#include <string.h>

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14012CEF0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14012CEF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14012CEF0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8


inline void Send(Event_14012CEF0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14012CEF0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

extern void* g_0000000141DEBD28[8];   // 0x0000000141DEBD28
struct Object_140114C80;
extern Object_140114C80* g_0000000141DEAAD8;   // 0x0000000141DEAAD8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
};
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140
bool sub_0000000140090E20(bool bA, bool bB);   // 0x0000000140090E20
void sub_0000000140164A50(bool bValue);   // 0x0000000140164A50
// iblis: differs the argument is a bool (only cl is set)

void sub_000000014007ACB0(unsigned int nMsg, unsigned long long wParam, long long lParam, void* p4, void* p5);   // 0x000000014007ACB0
// iblis: differs it has a fifth argument that nothing reads; this caller keeps room for it
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000

__forceinline void ClosePauseMenu_14012CEF0()
{
    auto nManager = sub_000000014005FAB0("ausePanelMessage", 0xaf640d4c86023fcfull);
    auto nEvent = sub_000000014005FAB0("lose", 0xaf63fe4c86022652ull);
    Event_14012CEF0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    Send(&tEvent);
}

__forceinline void SendSwitcher_14012CEF0(const char* pAction, unsigned long long nSeed)
{
    auto nAction = sub_000000014005FAB0(pAction, nSeed);
    auto nTarget = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Event_14012CEF0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "UISwitcher", sizeof("UISwitcher"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

// The escape key: does nothing while a dialog is up; closes the pause menu when it is open; otherwise, in controller
// mode, toggles the UI switcher, and with keyboard and mouse it opens the game menu or (after switching to controller
// mode) posts a menu button press.
// 0x000000014012CEF0
void sub_000000014012CEF0()
{
    if (g_0000000141DEBD28[0] |\
| g_0000000141DEBD28[1] |\
| g_0000000141DEBD28[2] |\
| g_0000000141DEBD28[3]
        |\
| g_0000000141DEBD28[4] |\
| g_0000000141DEBD28[5] |\
| g_0000000141DEBD28[6] |\
| g_0000000141DEBD28[7]
        |\
| g_0000000141DEAAD8)
        return;
    if (g_0000000141DDF000[9])
    {
        ClosePauseMenu_14012CEF0();
        return;
    }
    bool bClosed = sub_0000000140090E20(false, true);
    if (g_0000000141DCF25F)
    {
    UI* pUI = g_0000000141E076A8;
    const char* pAction;
    unsigned long long nSeed;
    Widget* pSwitcher = pUI ? sub_0000000140620140(pUI, "UISwitcher") : nullptr;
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
    SendSwitcher_14012CEF0(pAction, nSeed);
        return;
    }
    if (bClosed)
        return;
    sub_0000000140164A50(true);
    if (!g_0000000141DCF25F)
        return;
    sub_000000014007ACB0(0x1F, 0, 0, nullptr, nullptr);   // nothing reads the fifth; its value is not known
}
