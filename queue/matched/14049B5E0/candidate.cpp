#include "D2R/Allocator.h"
#include <cstring>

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

struct Item_140CB4170
{
    char _unk0x000[0x10];
    char szName[0x120 - 0x10];                         // +0x010
    unsigned char nClass;                              // +0x120
    unsigned char n121;                                // +0x121
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};
Item_140CB4170* sub_000000014047D030();   // 0x000000014047D030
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
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140493C70();   // 0x0000000140493C70

struct PlayerView_14049B5E0 : Widget
{
    void sub_00000001404945C0(int nClass, void* pAppearance, float fScale);   // 0x00000001404945C0
};

struct Optional_14049AC50
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04

    Optional_14049AC50() : bHasValue(false) {}
};
struct State_14049BE60
{
    char _unk0x000[0xDC4];
    int mode;                                          // +0xDC4
};
struct Queue_14049B5E0
{
    char _unk0x000[0x148];
    int nSlot;                                         // +0x148
};
struct Owner_1404998F0
{
    char _unk0x000[0x170];
    State_14049BE60* state;                            // +0x170
    Queue_14049B5E0* pQueue;                           // +0x178
};
struct Owner_14049AC50;
struct Owner_14049B870;
void* sub_000000014049AC50(Owner_14049AC50* pThis, Optional_14049AC50* pMode);   // 0x000000014049AC50
void sub_000000014047CF20(int nSlot);   // 0x000000014047CF20
void sub_000000014047DC00(unsigned int nAct);   // 0x000000014047DC00
void sub_000000014049BA00(Owner_14049B870* p);   // 0x000000014049BA00

extern int g_0000000141D26560;   // 0x0000000141D26560
extern int g_0000000141D265A0;   // 0x0000000141D265A0
extern bool g_0000000141C7817D;   // 0x0000000141C7817D
extern bool g_0000000141C7817E;   // 0x0000000141C7817E
extern bool g_0000000141C7817F;   // 0x0000000141C7817F
extern bool g_0000000141C78180;   // 0x0000000141C78180
extern bool g_0000000141C78181;   // 0x0000000141C78181
extern bool g_0000000141C78182;   // 0x0000000141C78182
extern bool g_0000000141C78183;   // 0x0000000141C78183
extern bool g_0000000141C78184;   // 0x0000000141C78184
extern char g_0000000141C78185[61];   // 0x0000000141C78185
extern char g_0000000141C78748;   // 0x0000000141C78748
extern unsigned short g_0000000141C7874C;   // 0x0000000141C7874C
extern unsigned char g_0000000141C78ABE;   // 0x0000000141C78ABE
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

inline unsigned long long GetCount_14049B5E0(int nMode)
{
    return !nMode ? (*(unsigned long long*)&g_0000000141D26560) : (*(unsigned long long*)&g_0000000141D265A0);
}

template <unsigned long long N>
inline void CopyText(char (&szTo)[N], const char* szFrom)
{
    const unsigned long long nText = strlen(szFrom);
    const unsigned long long nLength = nText < N - 1 ? nText : N - 1;
    memcpy(szTo, szFrom, nLength);
    szTo[nLength] = 0;
}

inline bool IsKind_14049B5E0(const WidgetType* pType, const WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// The widget as a player view, or null when it is of another type.
inline PlayerView_14049B5E0* Cast_14049B5E0(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    const WidgetType* const pWanted = reinterpret_cast<WidgetType*>(sub_0000000140493C70());
    if (!IsKind_14049B5E0(pWidget->GetType(), pWanted))
        return nullptr;
    return static_cast<PlayerView_14049B5E0*>(pWidget);
}

inline PlayerView_14049B5E0* FindPlayer_14049B5E0()
{
    if (g_0000000141E076A8)
    {
        if (Widget* const pMenu = sub_0000000140620140(g_0000000141E076A8, "MainMenuPanel"))
            return Cast_14049B5E0(reinterpret_cast<Widget*>(sub_00000001405F7C10(reinterpret_cast<Object_00000001405F7C10*>(pMenu), "Player")));
    }
    return nullptr;
}

// Puts the character at the chosen slot in the player's save data and selects it; without one, takes the character
// off the main menu.
// 0x000000014049B5E0
void sub_000000014049B5E0(Owner_1404998F0* pOwner)
{
    PlayerView_14049B5E0* const pPlayer = FindPlayer_14049B5E0();
    if (GetCount_14049B5E0(pOwner->state->mode) && pOwner->pQueue->nSlot >= 0)
    {
        Optional_14049AC50 tMode;
        Item_140CB4170* const pItem = static_cast<Item_140CB4170*>(sub_000000014049AC50(reinterpret_cast<Owner_14049AC50*>(pOwner), &tMode));
        if (pItem)
        {
            CopyText(g_0000000141C78185, pItem->szName);
            g_0000000141C7874C = pItem->nType;
            g_0000000141C78ABF = pItem->nLevel;
            g_0000000141C78748 = pItem->n121;
            g_0000000141C78ABE = pItem->nClass;
            g_0000000141C7817D = pItem->nClass == 0;
            g_0000000141C78181 = pItem->nClass == 4;
            g_0000000141C78180 = pItem->nClass == 2;
            g_0000000141C7817E = pItem->nClass == 3;
            g_0000000141C7817F = pItem->nClass == 1;
            g_0000000141C78182 = pItem->nClass == 5;
            g_0000000141C78183 = pItem->nClass == 6;
            g_0000000141C78184 = pItem->nClass == 7;
        }
        if (pItem != sub_000000014047D030())
        {
            sub_000000014047CF20(pOwner->pQueue->nSlot);
            const auto nAction = HashName("UpdateCharacterInfo");
            const auto nTarget = HashName("MainMenuHD");
            Event_140C4F430 tEvent;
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
            pPlayer->sub_00000001404945C0(8, nullptr, 0.0f);
        sub_000000014047DC00(0);
    }
    sub_000000014049BA00(reinterpret_cast<Owner_14049B870*>(pOwner));
}
