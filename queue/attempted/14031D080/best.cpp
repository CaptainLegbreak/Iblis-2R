#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2UnitStrc;
struct D2GameStrc;
struct Owner_1402C4E80;
struct Unit_1402C4E80;

struct Target_140313930
{
    int nId;                                // 0x000
    char unk0x004[0x2B8 - 0x04];
    uint8_t nNpcMode;                       // 0x2B8
};

struct NpcAction_14031D080;
typedef bool (*NpcActionFn_14031D080)(NpcAction_14031D080* pAction, uint16_t nClassId, D2UnitStrc* pPlayer, void* pQuestFlags, D2UnitStrc* pMonster);

struct NpcAction_14031D080
{
    char unk0x000[0x10];
    uint8_t nMode;                          // 0x010
    char unk0x011[0x300 - 0x11];
    NpcActionFn_14031D080 pfnActive;        // 0x300
    char unk0x308[0x310 - 0x308];
    NpcAction_14031D080* pPrev;             // 0x310
};

struct NpcActionList_14031D080
{
    NpcAction_14031D080* pLast;             // 0x00
    char unk0x08[4];
    int bReady;                             // 0x0C
};

struct D2GameStrc
{
    char unk0x0000[0x106];
    uint8_t nVersion;                       // 0x0106
    char unk0x0107[0x21D8 - 0x107];
    NpcActionList_14031D080* pNpcActions;   // 0x21D8
};

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    Target_140313930* pClient;              // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
};

struct Record_1400670E0
{
    char unk0x00[0x3D];
    uint8_t nFlags;                         // 0x3D
};

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830
Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct NpcPacket_14031D080
{
    uint16_t nHeader;                       // 0x00
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline Target_140313930* SUNIT_GetClient(D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer->dwUnitType == 0 && pPlayer->pPlayerData->pClient);
    return pPlayer->pPlayerData->pClient;
}

inline void* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2_ASSERT(pPlayer->pPlayerData);
    return sub_00000001402C4E80(reinterpret_cast<Owner_1402C4E80*>(pGame), reinterpret_cast<Unit_1402C4E80*>(pPlayer));
}

inline void SendNpcPacket(D2UnitStrc* pPlayer, int nUnitId)
{
    if (pPlayer->dwUnitType != 0)
        return;
    NpcPacket_14031D080 tPacket;
    tPacket.nHeader = 0x18A;
    tPacket.nUnitId = nUnitId;
    Target_140313930* pClient = pPlayer->pPlayerData->pClient;
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
    }
}

// Tells a player's client that an NPC has something for them, when one of the game's actions for the client's mode says so.
// 0x000000014031D080
int sub_000000014031D080(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pMonster)
{
    D2_ASSERT(pPlayer && pPlayer->dwUnitType == 0);
    D2_ASSERT(pMonster && pMonster->dwUnitType == 1);
    const int nClassId = pMonster->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pGame->nVersion, nClassId);
    if (!pRecord || !(pRecord->nFlags & 2))
        return 0;
    NpcActionList_14031D080* pList = pGame->pNpcActions;
    D2_ASSERT(pList->bReady);
    const uint8_t nMode = SUNIT_GetClient(pPlayer)->nNpcMode;
    for (NpcAction_14031D080* pAction = pList->pLast; pAction; pAction = pAction->pPrev)
    {
        if (pAction->nMode != nMode)
            continue;
        D2_ASSERT(pAction->pfnActive);
        void* pFlags = PLAYER_GetQuestFlags(pGame, pPlayer);
        D2_ASSERT(pFlags);
        if (pAction->pfnActive(pAction, nClassId, pPlayer, pFlags, pMonster))
        {
            SendNpcPacket(pPlayer, pMonster->dwUnitId);
            return 1;
        }
    }
    return 0;
}
