#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140CCA320
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CCA320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA320* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA320* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA320*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pMessage->pData);
}

struct Selection_1404C9C90
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};
extern Selection_1404C9C90 g_0000000141E157C8;   // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0
extern int g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs The conditional selection reads a 64-bit count.
extern int g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs The conditional selection reads a 64-bit count.

struct View_1406B2F30;
void sub_000000014067F7A0(View_1406B2F30* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
struct Owner_14067FE50;
void sub_000000014067FE50(Owner_14067FE50* pOwner);   // 0x000000014067FE50
struct Owner_1404E6040;
void sub_00000001404E7E30(Owner_1404E6040* pOwner);   // 0x00000001404E7E30

struct State_1404E8740 { char pad[0xDC4]; int mode; };
struct Owner_1404E80C0
{
    char pad[0x170];
    State_1404E8740* state;
    void* pQueue;
    char pad180[0x80];
    bool dirty;
    bool bReset;                        // 0x201
};

// Refreshes the character list: clears it when empty, else selects the first entry after a reset or the
// remembered selection, then asks the main menu to update the character info.
// 0x00000001404E8130
void sub_00000001404E8130(Owner_1404E80C0* p)
{
    int nMode = p->state->mode;
    if (!(!nMode ? (*(unsigned long long*)&g_0000000141E157E0) : (*(unsigned long long*)&g_0000000141E15820)))
    {
        sub_000000014067FE50((Owner_14067FE50*)p->pQueue);
    }
    else if (p->bReset)
    {
        bool bOn = true;
        sub_000000014067F7A0((View_1406B2F30*)p->pQueue, 0, bOn, bOn);
        p->bReset = false;
    }
    else
    {
        Selection_1404C9C90& tSelection = nMode == 1 ? g_0000000141E157F0 : g_0000000141E157C8;
        unsigned long long nIndex = tSelection.bValid ? tSelection.nIndex : 0;
        bool bOn = true;
        sub_000000014067F7A0((View_1406B2F30*)p->pQueue, (int)nIndex, bOn, bOn);
    }
    sub_00000001404E7E30((Owner_1404E6040*)p);
    auto nAction = HashName("UpdateCharacterInfo");
    auto nTarget = HashName("MainMenuHD");
    Event_140CCA320 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    Send(&tEvent);
}
