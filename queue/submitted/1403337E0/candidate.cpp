#include <string.h>
#include <intrin.h>
#include "D2Assert.h"

// The verified body of a function this one calls, in its own types: the original was linked with it known, so its
// registers are known too.
namespace Known_140333350
{
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
struct IAllocator_415AEB00;
struct Allocator_140333350
{
    virtual void Slot00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
};

// One entry of a player's list of the players it has dealt with.
struct Node_14037F410
{
    unsigned nUnitId;                       // 0x00
    char unk0x04[0x10 - 0x04];
    int unk0x10;                            // 0x10
    int unk0x14;                            // 0x14
    Node_14037F410* pNext;                  // 0x18
};

struct D2PlayerDataStrc
{
    char unk0x00[0x88];
    Node_14037F410* pList;                  // 0x88
};

struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xAD0];
    unsigned int aStates[8];                // 0xAF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x08 - 0x04];
    unsigned dwUnitId;                      // 0x008
    char unk0x00C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0xD8 - 0x90];
    void* pUnkD8;                           // 0x0D8
    char unk0x0E0[0x1BD - 0xE0];
    uint8_t tableIndex;                     // 0x1BD
};

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};

struct HeapInit_1407D0100;
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
HeapInit_1407D0100* sub_000000014075F1C0();   // 0x000000014075F1C0
// iblis: differs the same parameters, under the types this unit uses
unsigned short sub_00000001403330E0(void* context, D2UnitStrc* player);   // 0x00000001403330E0
Node_14037F410* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
// iblis: differs the same parameters, under the types this unit uses

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->nFlags >= 0)
        return 0;
    return (pStats->aStates[nState >> 5] & (1 << (nState & 31))) != 0;
}

__forceinline unsigned int UNITS_GetId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return ~0u;
    return pUnit->dwUnitId;
}

__forceinline uint16_t GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

__forceinline void Push(D2PlayerDataStrc* pData, Node_14037F410* pNode)
{
    if (pData)
    {
        pNode->pNext = pData->pList;
        pData->pList = pNode;
    }
}

__forceinline void Push(D2PlayerDataStrc& tData, Node_14037F410& tNode)
{
    tNode.pNext = tData.pList;
    tData.pList = &tNode;
}

// Puts the other player on a player's list, unless one of them is in one of two states or it is on the list already.
// 0x0000000140333350
// 0x0000000140333350
static __declspec(noinline) void sub_0000000140333350(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pPlayer->pPlayerData;
    if (pPlayer == pOther)
        return;
    if (STATES_CheckState(pOther, 7) || STATES_CheckState(pPlayer, 7))
        return;
    if (STATES_CheckState(pOther, 186) || STATES_CheckState(pPlayer, 186))
        return;
    if (sub_00000001403331D0(pPlayer, pOther))
        return;
    sub_000000014075F1C0();
    Node_14037F410* pNode = static_cast<Node_14037F410*>(reinterpret_cast<Allocator_140333350*>(&allocator)->Alloc(sizeof(Node_14037F410), 16));
    *pNode = Node_14037F410();
    pNode->nUnitId = UNITS_GetId(pOther);
    if (GetPartyId(pOther) != 0xFFFF)
        pNode->unk0x10 = 1;
    else
        pNode->unk0x10 = 0;

    Push(*pPlayerData, *pNode);

}

template <class A0, class A1, class A2> __forceinline void Call(A0 a0, A1 a1, A2 a2)
{
    sub_0000000140333350((D2GameStrc*)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2);
}
}
// iblis: std:c++17

struct D2GameStrc;
struct Target_140313930
{
    int nId;                                // 0x000
};
struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void Send(int nId, StringRange_140313930* pRange);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Node_140333B90
{
    unsigned int nUnitId;                   // 0x00
    unsigned short wFlags;                  // 0x04
    char unk0x06[0x10 - 0x06];
    int nUnk10;                             // 0x10: the two are in one party
    int nUnk14;                             // 0x14
    Node_140333B90* pNext;                  // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0x88];
    Node_140333B90* pList;                  // 0x88
    char unk0x90[0xF0 - 0x90];
    Target_140313930* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    char unk0x00C[0x10 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0xD8 - 0x18];
    void* pUnkD8;                           // 0x0D8: the unit's game
};
#pragma pack(push, 1)
struct Packet8C_1403337E0
{
    unsigned char nHeader;                  // 0x00
    int dwUnitId;                           // 0x01
    int dwOtherId;                          // 0x05
    unsigned short wFlags;                  // 0x09
};
struct Packet8D_1403337E0
{
    unsigned char nHeader;                  // 0x00
    int dwUnitId;                           // 0x01
    unsigned short nPartyId;                // 0x05
};
#pragma pack(pop)

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pUnit);   // 0x00000001403330E0
inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}
void D2GAME_PACKETS_SendPacket0x8B(D2UnitStrc*, D2UnitStrc*);   // 0x00000001403336A0

Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0

inline unsigned short GetPartyId_1403337E0(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
inline void SendPacket_1403337E0(D2UnitStrc* pUnit, const void* pPacket, int nSize)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    Target_140313930* pClient = pUnit->pPlayerData->pClient;
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    const int nId = pClient->nId;
    StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(nId, &tRange);
}
inline void SendPartyId_1403337E0(D2UnitStrc* pReceiver, D2UnitStrc* pUnit)
{
    Packet8D_1403337E0 tPacket;
    tPacket.nHeader = 0x8D;
    tPacket.dwUnitId = UNITS_GetUnitId(pUnit);
    tPacket.nPartyId = GetPartyId_1403337E0(pUnit);
    SendPacket_1403337E0(pReceiver, &tPacket, sizeof(tPacket));
}
inline void SendRelation_1403337E0(D2UnitStrc* pReceiver, int nUnitId, int nOtherId, unsigned short wFlags)
{
    Packet8C_1403337E0 tPacket;
    tPacket.nHeader = 0x8C;
    tPacket.dwUnitId = nUnitId;
    tPacket.dwOtherId = nOtherId;
    tPacket.wFlags = wFlags;
    SendPacket_1403337E0(pReceiver, &tPacket, sizeof(tPacket));
}
inline void SetSameParty_1403337E0(D2UnitStrc* pUnit, D2UnitStrc* pOther, int bSet)
{
    Node_140333B90* pNode = sub_00000001403331D0(pUnit, pOther);
    if (pUnit != pOther && pNode)
        pNode->nUnk10 = bSet;
}

// Adds two players to each other's lists and tells the second one the first one's party and relations.
// 0x00000001403337E0
void sub_00000001403337E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther)
{
    const int nUnitId = UNITS_GetUnitId(pUnit);
    Known_140333350::Call(pGame, pUnit, pOther);
    // The callee never reads its game (LTCG dropped it), so the second link passes null.
    Known_140333350::Call((void*)nullptr, pOther, pUnit);
    SendPartyId_1403337E0(pOther, pUnit);
    SetSameParty_1403337E0(pUnit, pOther, 0);
    if (GetPartyId_1403337E0(pUnit) == 0xFFFF)
        SetSameParty_1403337E0(pOther, pUnit, 0);
    else
        SetSameParty_1403337E0(pOther, pUnit, 1);
    D2GAME_PACKETS_SendPacket0x8B(pOther, pUnit);
    D2GAME_PACKETS_SendPacket0x8B(pUnit, pOther);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    for (Node_140333B90* pNode = pUnit->pPlayerData->pList; pNode; pNode = pNode->pNext)
        SendRelation_1403337E0(pOther, nUnitId, pNode->nUnitId, pNode->wFlags);
}
