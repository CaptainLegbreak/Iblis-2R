#include "D2R/Allocator.h"
#include <cstring>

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

struct Item_140D37580
{
    char _unk0x000[0x10];
    char szName[0x120 - 0x10];                         // +0x010
    unsigned char nClass;                              // +0x120
    unsigned char n121;                                // +0x121
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};
Item_140D37580* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the function takes no argument; this caller leaves rcx alone

struct WidgetType
{
    char _unk0x00[0x10];
    WidgetType* parent;                                // +0x10
};
struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual WidgetType* GetType();                     // 0x58
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_00000001404E0450();   // 0x00000001404E0450

struct PlayerView_1404E7E30 : Widget
{
    void sub_00000001404E0DA0(int nClass, void* pAppearance, float fScale);   // 0x00000001404E0DA0
};

struct Optional_1404E74A0
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04

    Optional_1404E74A0() : bHasValue(false) {}
};
struct State_1404E8740
{
    char _unk0x000[0xDC4];
    int mode;                                          // +0xDC4
};
struct Queue_1404E7E30
{
    char _unk0x000[0x148];
    int nSlot;                                         // +0x148
};
struct Owner_1404E6040
{
    char _unk0x000[0x170];
    State_1404E8740* state;                            // +0x170
    Queue_1404E7E30* pQueue;                           // +0x178
};
struct Owner_1404E74A0;
struct Owner_1404E80C0;
void* sub_00000001404E74A0(Owner_1404E74A0* pThis, Optional_1404E74A0* pMode);   // 0x00000001404E74A0
void sub_00000001404C9350(int nSlot);   // 0x00000001404C9350
void sub_00000001404CA030(unsigned int nAct);   // 0x00000001404CA030
void sub_00000001404E8250(Owner_1404E80C0* p);   // 0x00000001404E8250

extern int g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the list's count is compared here as a 64-bit size
extern int g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the list's count is compared here as a 64-bit size
extern bool g_0000000141D6738D;   // 0x0000000141D6738D
extern bool g_0000000141D6738E;   // 0x0000000141D6738E
extern bool g_0000000141D6738F;   // 0x0000000141D6738F
extern bool g_0000000141D67390;   // 0x0000000141D67390
extern bool g_0000000141D67391;   // 0x0000000141D67391
extern bool g_0000000141D67392;   // 0x0000000141D67392
extern bool g_0000000141D67393;   // 0x0000000141D67393
extern bool g_0000000141D67394;   // 0x0000000141D67394
extern char g_0000000141D67395[61];   // 0x0000000141D67395
extern char g_0000000141D67959;   // 0x0000000141D67959
extern unsigned short g_0000000141D6795D;   // 0x0000000141D6795D
extern unsigned char g_0000000141D67CCF;   // 0x0000000141D67CCF
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

inline unsigned long long GetCount_1404E7E30(int nMode)
{
    return !nMode ? (*(unsigned long long*)&g_0000000141E157E0) : (*(unsigned long long*)&g_0000000141E15820);
}

template <unsigned long long N>
inline void CopyText(char (&szTo)[N], const char* szFrom)
{
    const unsigned long long nText = strlen(szFrom);
    const unsigned long long nLength = nText < N - 1 ? nText : N - 1;
    memcpy(szTo, szFrom, nLength);
    szTo[nLength] = 0;
}

inline bool IsKind_1404E7E30(const WidgetType* pType, const WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget as a player view, or null when it is of another type.
inline PlayerView_1404E7E30* Cast_1404E7E30(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    const WidgetType* const pWanted = reinterpret_cast<WidgetType*>(sub_00000001404E0450());
    if (!IsKind_1404E7E30(pWidget->GetType(), pWanted))
        return nullptr;
    return static_cast<PlayerView_1404E7E30*>(pWidget);
}

inline PlayerView_1404E7E30* FindPlayer_1404E7E30()
{
    if (g_0000000141EF6910)
    {
        if (Widget* const pMenu = sub_000000014068FC60(g_0000000141EF6910, "MainMenuPanel"))
            return Cast_1404E7E30(reinterpret_cast<Widget*>(sub_0000000140667550(reinterpret_cast<Object_0000000140667550*>(pMenu), "Player")));
    }
    return nullptr;
}

// Puts the character at the chosen slot in the player's save data and selects it; without one, takes the character
// off the main menu.
// 0x00000001404E7E30
void sub_00000001404E7E30(Owner_1404E6040* pOwner)
{
    PlayerView_1404E7E30* const pPlayer = FindPlayer_1404E7E30();
    if (GetCount_1404E7E30(pOwner->state->mode) && pOwner->pQueue->nSlot >= 0)
    {
        Optional_1404E74A0 tMode;
        Item_140D37580* const pItem = static_cast<Item_140D37580*>(sub_00000001404E74A0(reinterpret_cast<Owner_1404E74A0*>(pOwner), &tMode));
        if (pItem)
        {
            CopyText(g_0000000141D67395, pItem->szName);
            g_0000000141D6795D = pItem->nType;
            g_0000000141D67CD0 = pItem->nLevel;
            g_0000000141D67959 = pItem->n121;
            g_0000000141D67CCF = pItem->nClass;
            g_0000000141D6738D = pItem->nClass == 0;
            g_0000000141D67391 = pItem->nClass == 4;
            g_0000000141D67390 = pItem->nClass == 2;
            g_0000000141D6738E = pItem->nClass == 3;
            g_0000000141D6738F = pItem->nClass == 1;
            g_0000000141D67392 = pItem->nClass == 5;
            g_0000000141D67393 = pItem->nClass == 6;
            g_0000000141D67394 = pItem->nClass == 7;
        }
        if (pItem != sub_00000001404C9460())
        {
            sub_00000001404C9350(pOwner->pQueue->nSlot);
            const auto nAction = HashName("UpdateCharacterInfo");
            const auto nTarget = HashName("MainMenuHD");
            Event_140CCA320 tEvent;
            tEvent.pData = nullptr;
            tEvent.bFlag = true;
            tEvent.nManager = nTarget;
            tEvent.nEvent = nAction;
            Send(&tEvent);
        }
    }
    else
    {
        if (pPlayer)
            pPlayer->sub_00000001404E0DA0(8, nullptr, 0.0f);
        sub_00000001404CA030(0);
    }
    sub_00000001404E8250(reinterpret_cast<Owner_1404E80C0*>(pOwner));
}
