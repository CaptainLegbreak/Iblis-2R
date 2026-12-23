#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D08A70
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D08A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D08A70* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140D08A70* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D08A70*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}


extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern char g_00000001419E89E0[];   // 0x00000001419E89E0
extern char g_00000001419E95F0[];   // 0x00000001419E95F0
void sub_00000001401590D0();   // 0x00000001401590D0

struct Screen_0000000140D07810
{
    char _unk0x00[0x1AA];
    bool bActive;
};

// Restore the saved key bindings and toggle the menu.
// 0x0000000140D08A70
void sub_0000000140D08A70(Screen_0000000140D07810* pScreen)
{
    pScreen->bActive = false;
    memcpy(g_00000001419E95F0, g_00000001419E89E0, 0x564);
    sub_00000001401590D0();
    auto nAction = HashName("ToggleChildPanel");
    auto nTarget = HashName("SettingsPanelMessage");
    Event_140D08A70 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "KeyBindingMenu", sizeof("KeyBindingMenu"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
