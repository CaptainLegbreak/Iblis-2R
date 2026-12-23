#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_14017FEB0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_14017FEB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14017FEB0* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_14017FEB0* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_14017FEB0*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct PlayerData_14017FEB0
{
    char pad000[0x1C8];
    int aTalk[4];                           // 0x1C8
};
struct Unit_14017FEB0
{
    int nType;                              // 0x00
    char pad04[0x0C];
    PlayerData_14017FEB0* pPlayerData;      // 0x10
    char pad18[0x124 - 0x18];
    unsigned int nFlags;                    // 0x124
};
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EDAF60;   // 0x0000000141EDAF60
void sub_0000000140178930();   // 0x0000000140178930
void sub_00000001401485E0(char nCode, int nValue);   // 0x00000001401485E0
void sub_000000014013D6E0();   // 0x000000014013D6E0
void sub_00000001400A1070(int, int);   // 0x00000001400A1070

__forceinline void ClosePanel_14017FEB0()
{
    auto nAction = HashName("ClosePanel");
    auto nTarget = HashName("PanelManager");
    Event_14017FEB0 tEvent;
    tEvent.pData = nullptr;
    tEvent.bFlag = true;
    tEvent.nManager = nTarget;
    tEvent.nEvent = nAction;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "NpcDialogPanel", sizeof("NpcDialogPanel"));
    tEvent.bFlag = true;
    Send(&tEvent);
}

// Ends the NPC dialog: tells the dialog its scrolling text ended, clears the player's talk state, marks the NPC as
// talked to, tells the server, and closes the NPC dialog panel.
// 0x000000014017FEB0
void sub_000000014017FEB0(int nNpcId)
{
    {
        auto nTarget = sub_00000001400649B0("ialogMessage", 0xaf63f94c86021dd3ull);
        auto nAction = sub_00000001400649B0("crollingTextEnd", 0xaf640e4c86024182ull);
        Event_14017FEB0 tEvent;
        tEvent.pData = nullptr;
        tEvent.bFlag = true;
        tEvent.nManager = nTarget;
        tEvent.nEvent = nAction;
        auto pReceiver = reinterpret_cast<Manager_14017FEB0*>(g_0000000141EF6910);
        if (pReceiver)
        {
            pReceiver->Send(&tEvent);
            if (tEvent.pData)
                reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(tEvent.pData);
        }
    }
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit_14017FEB0* pPlayer = (Unit_14017FEB0*)sub_0000000140073B10(g_PlayerIndex);
        if (pPlayer && pPlayer->nType == 0 && pPlayer->pPlayerData)
        {
            pPlayer->pPlayerData->aTalk[0] = 0;
            pPlayer->pPlayerData->aTalk[1] = 0;
            pPlayer->pPlayerData->aTalk[2] = 0;
            pPlayer->pPlayerData->aTalk[3] = 0;
        }
    }
    sub_0000000140178930();
    Unit_14017FEB0* pNpc = (Unit_14017FEB0*)sub_000000014006DD30(nNpcId, 1);
    if (pNpc)
        pNpc->nFlags |= 2;
    sub_00000001401485E0(0x30, nNpcId);
    sub_000000014013D6E0();
    g_0000000141EDAF60 = 0;
    sub_00000001400A1070(8, 0);
    ClosePanel_14017FEB0();
}
