#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C4F430
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C4F430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C4F430* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C4F430* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C4F430*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Selection_14047D860
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;   // 0x0000000141D26570
extern int g_0000000141D26560;   // 0x0000000141D26560
extern int g_0000000141D265A0;   // 0x0000000141D265A0

struct View_140643740;
void sub_000000014060FE50(View_140643740* pView, int nId, bool bForce, bool bNotify);   // 0x000000014060FE50
struct Owner_1406104B0;
void sub_00000001406104B0(Owner_1406104B0* pOwner);   // 0x00000001406104B0
struct Owner_1404998F0;
void sub_000000014049B5E0(Owner_1404998F0* pOwner);   // 0x000000014049B5E0

struct State_14049BE60 { char pad[0xDC4]; int mode; };
struct Owner_14049B870
{
    char pad[0x170];
    State_14049BE60* state;
    void* pQueue;
    char pad180[0x80];
    bool dirty;
    bool bReset;                        // 0x201
};

// Refreshes the character list: clears it when empty, else selects the first entry after a reset or the
// remembered selection, then asks the main menu to update the character info.
// 0x000000014049B8E0
void sub_000000014049B8E0(Owner_14049B870* p)
{
    int nMode = p->state->mode;
    if (!(!nMode ? (*(unsigned long long*)&g_0000000141D26560) : (*(unsigned long long*)&g_0000000141D265A0)))
    {
        sub_00000001406104B0((Owner_1406104B0*)p->pQueue);
    }
    else if (p->bReset)
    {
        bool bOn = true;
        sub_000000014060FE50((View_140643740*)p->pQueue, 0, bOn, bOn);
        p->bReset = false;
    }
    else
    {
        Selection_14047D860& tSelection = nMode == 1 ? g_0000000141D26570 : g_0000000141D26548;
        unsigned long long nIndex = tSelection.bValid ? tSelection.nIndex : 0;
        bool bOn = true;
        sub_000000014060FE50((View_140643740*)p->pQueue, (int)nIndex, bOn, bOn);
    }
    sub_000000014049B5E0((Owner_1404998F0*)p);
    auto nAction = HashName("UpdateCharacterInfo");
    auto nTarget = HashName("MainMenuHD");
    Event_140C4F430 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    Send(&tEvent);
}
