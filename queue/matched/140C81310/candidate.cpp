#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C81310
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C81310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C81310* pMessage);
};

struct Focus_140C81310;
struct UI
{
    char pad0x00[0xD0];
    Focus_140C81310* group;                 // 0xD0
};
static UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C81310* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C81310*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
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
struct Focus_140C81310
{
    char pad000[0x188];
    Widget* pFocused;                       // 0x188
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
void sub_0000000140133DD0(void* p0);   // 0x0000000140133DD0
void sub_00000001405ED370(void* p, bool b);    // 0x00000001405ED370
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct StatsScreen_140C81310 : Widget
{
    char pad68[0x168 - 0x68];
    void* pSelected;                        // 0x168
};

// Closing the stats screen: unloads the advanced stats panel; in game, when this screen had focus, focuses the first
// visible of panels 2 and 30, then restores the cursor and focus; finally calls slot 7 of each active child.
// 0x0000000140C81310
void sub_0000000140C81310(StatsScreen_140C81310* pScreen)
{
    pScreen->pSelected = nullptr;
    auto nAction = HashName("UnloadPanel");
    auto nTarget = HashName("PanelManager");
    Event_140C81310 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "AdvancedStatsPanel", sizeof("AdvancedStatsPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
    if (g_0000000141DCF25F)
    {
        if (g_0000000141E076A8->group->pFocused == pScreen)
        {
            Widget* pFirst = sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(2));
            Widget* pSecond = nullptr;
            if (g_0000000141E076A8)
                pSecond = sub_0000000140620140(g_0000000141E076A8, sub_000000014008FF60(0x1e));
            if (pFirst && pFirst->visible)
                sub_00000001405FECC0((Object_140C4D2B0*)pFirst);
            else if (pSecond && pSecond->visible)
                sub_00000001405FECC0((Object_140C4D2B0*)pSecond);
        }
        g_0000000141DEBB2D = 1;
        sub_0000000140133DD0((*(void**)&g_0000000141DEBB30));
        sub_00000001405ED370(g_0000000141E076A8->group, true);
    }
    Widget** ppEnd = pScreen->begin + pScreen->count;
    for (Widget** ppChild = pScreen->begin; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->active)
            (*ppChild)->Vf7();
    }
}
