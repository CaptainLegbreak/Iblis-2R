#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14014DB10
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14014DB10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14014DB10* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_14014DB10* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14014DB10*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct PlayerData_14014DB10
{
    char pad000[0x1C8];
    int aTalk[4];                           // 0x1C8
};
struct Unit_14014DB10
{
    int nType;                              // 0x00
    char pad04[0x0C];
    PlayerData_14014DB10* pPlayerData;      // 0x10
    char pad18[0x124 - 0x18];
    unsigned int nFlags;                    // 0x124
};
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
inline Unit* GetUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct List_140296930;
void sub_0000000140296930(List_140296930* pList);   // 0x0000000140296930
extern List_140296930* g_0000000141DEAB88;   // 0x0000000141DEAB88
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

inline void FreeList_14014DB10()
{
    List_140296930* const pList = g_0000000141DEAB88;
    if (pList)
    {
        sub_0000000140296930(pList);
        sub_000000014075F1C0();
        reinterpret_cast<IAllocator*>((char*)&allocator)->Free(pList);
        g_0000000141DEAB88 = nullptr;
    }
}
#pragma pack(push, 1)
struct Packet_14014DB10
{
    unsigned char nId;                      // 0x00
    int nNpcId;                             // 0x01
};
#pragma pack(pop)
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
void sub_0000000140149800();   // 0x0000000140149800
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
void sub_00000001401181A0();   // 0x00000001401181A0
void sub_00000001400909B0(int, int);   // 0x00000001400909B0

__forceinline void ClosePanel_14014DB10()
{
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_14014DB10 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), "NpcDialogPanel", sizeof("NpcDialogPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Ends the NPC dialog: tells the dialog its scrolling text ended, clears the player's talk state, marks the NPC as
// talked to, tells the server, and closes the NPC dialog panel.
// 0x000000014014DB10
void sub_000000014014DB10(int nNpcId)
{
    {
        auto nTarget = sub_000000014005FAB0("ialogMessage", 0xaf63f94c86021dd3ull);
        auto nAction = sub_000000014005FAB0("crollingTextEnd", 0xaf640e4c86024182ull);
        Event_14014DB10 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        auto pReceiver = reinterpret_cast<Manager_14014DB10*>(g_0000000141E076A8);
        if (pReceiver)
        {
            pReceiver->Send(&tEvent);
            if (tEvent.pData)
                reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(tEvent.pData);
        }
    }
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit_14014DB10* pPlayer = (Unit_14014DB10*)sub_000000014006B290(g_PlayerIndex);
        if (pPlayer && pPlayer->nType == 0 && pPlayer->pPlayerData)
        {
            pPlayer->pPlayerData->aTalk[0] = 0;
            pPlayer->pPlayerData->aTalk[1] = 0;
            pPlayer->pPlayerData->aTalk[2] = 0;
            pPlayer->pPlayerData->aTalk[3] = 0;
        }
    }
    sub_0000000140149800();
    Unit_14014DB10* pNpc = (Unit_14014DB10*)GetUnit(nNpcId, 1);
    if (pNpc)
        pNpc->nFlags |= 2;
    Packet_14014DB10 tPacket;
    tPacket.nId = 0x30;
    tPacket.nNpcId = nNpcId;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
    sub_00000001401181A0();
    FreeList_14014DB10();
    g_0000000141DEBCF0 = 0;
    sub_00000001400909B0(8, 0);
    ClosePanel_14014DB10();
}
