#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D036A0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D036A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D036A0* pMessage);
};

struct Focus_140D036A0;
struct UI
{
    char pad0x00[0xD0];
    Focus_140D036A0* group;                 // 0xD0
};
static UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140D036A0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140D036A0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

struct Widget
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6();
    virtual void Vf7();   // 0x38
    char pad08[0x48];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
};
struct Focus_140D036A0
{
    char pad000[0x188];
    Widget* pFocused;                       // 0x188
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
const char* sub_00000001400A0720(int);   // 0x00000001400A0720
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
void sub_000000014015FA50(void* p0);   // 0x000000014015FA50
void sub_000000014065CCD0(void* p, bool b);    // 0x000000014065CCD0
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs this caller passes the cursor position as one 8-byte value
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct StatsScreen_140D036A0 : Widget
{
    char pad68[0x168 - 0x68];
    void* pSelected;                        // 0x168
};

// Closing the stats screen: unloads the advanced stats panel; in game, when this screen had focus, focuses the first
// visible of panels 2 and 30, then restores the cursor and focus; finally calls slot 7 of each active child.
// 0x0000000140D036A0
void sub_0000000140D036A0(StatsScreen_140D036A0* pScreen)
{
    pScreen->pSelected = nullptr;
    auto nAction = HashName("UnloadPanel");
    auto nTarget = HashName("PanelManager");
    Event_140D036A0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "AdvancedStatsPanel", sizeof("AdvancedStatsPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    if (g_0000000141EBE4B7)
    {
        if (g_0000000141EF6910->group->pFocused == pScreen)
        {
            Widget* pFirst = sub_000000014068FC60(g_0000000141EF6910, sub_00000001400A0720(2));
            Widget* pSecond = nullptr;
            if (g_0000000141EF6910)
                pSecond = sub_000000014068FC60(g_0000000141EF6910, sub_00000001400A0720(0x1e));
            if (pFirst && pFirst->visible)
                sub_000000014066E600((Object_140CC84C0*)pFirst);
            else if (pSecond && pSecond->visible)
                sub_000000014066E600((Object_140CC84C0*)pSecond);
        }
        g_0000000141EDADCD = 1;
        sub_000000014015FA50(g_0000000141EDADD0);
        sub_000000014065CCD0(g_0000000141EF6910->group, true);
    }
    Widget** ppEnd = pScreen->begin + pScreen->count;
    for (Widget** ppChild = pScreen->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Vf7();
    }
}
