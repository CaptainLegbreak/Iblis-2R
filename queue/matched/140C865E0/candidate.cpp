#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C865E0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C865E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C865E0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C865E0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C865E0*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}


extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern char g_00000001418F9980[];   // 0x00000001418F9980
extern char g_00000001418FA580[];   // 0x00000001418FA580
void sub_000000014012E0B0();   // 0x000000014012E0B0

struct Screen_0000000140C85380
{
    char _unk0x00[0x1AA];
    bool bActive;
};

// Restore the saved key bindings and toggle the menu.
// 0x0000000140C865E0
void sub_0000000140C865E0(Screen_0000000140C85380* pScreen)
{
    pScreen->bActive = false;
    memcpy(g_00000001418FA580, g_00000001418F9980, 0x564);
    sub_000000014012E0B0();
    auto nAction = HashName("ToggleChildPanel");
    auto nTarget = HashName("SettingsPanelMessage");
    Event_140C865E0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "KeyBindingMenu", sizeof("KeyBindingMenu"));
    tEvent.bFlag = true;
    Send(&tEvent);
}
