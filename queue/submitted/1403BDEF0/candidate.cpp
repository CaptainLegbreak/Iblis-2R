// Turns down or takes back a party invitation, after Iblis-Codex's PARTY_AddPlayerToParty (Source/D2Game/UNIT/Party.cpp).
#include "D2Assert.h"

struct HeapInit_14075F1C0;
struct IAllocator_415AEB00;

struct D2GameStrc;
struct Node_140333B90
{
    unsigned nUnitId;                       // 0x00
    char unk0x04[0x10 - 0x04];
    int nRelation;                          // 0x10
    char unk0x14[0x18 - 0x14];
    Node_140333B90* pNext;                  // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    void* pClient;                          // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0xC0];
    void* pUnkD8;                           // 0x0D8
    char unk0x0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2PartyNodeStrc
{
    int nUnitGUID;                          // 0x00
    char unk0x04[0x4];
    D2PartyNodeStrc* pNext;                 // 0x08
};
struct D2PartyStrc
{
    unsigned short nPartyId;                // 0x00
    char unk0x02[0x6];
    D2PartyNodeStrc* pPartyNodes;           // 0x08
    D2PartyStrc* pNext;                     // 0x10
};
struct D2PartyControlStrc
{
    unsigned short nNextId;                 // 0x00
    char unk0x02[0x6];
    D2PartyStrc* pFirst;                    // 0x08
};
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char unk0x3630[0x2030];
    D2PartyControlStrc* pPartyControl;      // 0x5660
};
struct Game_1403C2B40;
unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pUnit);   // 0x00000001403330E0
Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
void sub_0000000140333350(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x0000000140333350
void D2GAME_PACKETS_SendPacket0x8B(D2UnitStrc*, D2UnitStrc*);   // 0x00000001403336A0
void sub_00000001403BD740(void* pClient, int nUnitId, int nMessage);   // 0x00000001403BD740

inline unsigned short UNITS_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void* PLAYER_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

__forceinline void PARTY_UpdateRelation(D2UnitStrc* pPlayer, D2UnitStrc* pOther)
{
    if (UNITS_GetPartyId(pOther) != 0xFFFF)
    {
        Node_140333B90* pNode = sub_00000001403331D0(pPlayer, pOther);
        if (pNode)
            pNode->nRelation = 1;
    }
    else
    {
        Node_140333B90* pNode = sub_00000001403331D0(pPlayer, pOther);
        if (pNode)
            pNode->nRelation = 0;
    }
}

// 0x00000001403BDEF0
bool sub_00000001403BDEF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pOther, int nUnused)
{
    if (nUnused)
        return false;
    // The callee never reads its game (LTCG dropped it), so the second link passes null.
    sub_0000000140333350(pGame, pPlayer, pOther);
    sub_0000000140333350(nullptr, pOther, pPlayer);
    Node_140333B90* pNode = sub_00000001403331D0(pPlayer, pOther);
    if (pPlayer != pOther && pNode && static_cast<unsigned short>(pNode->nRelation) == 4)
    {
        PARTY_UpdateRelation(pPlayer, pOther);
        PARTY_UpdateRelation(pOther, pPlayer);
        sub_00000001403BD740(PLAYER_GetClient(pOther), UNITS_GetUnitId(pPlayer), 6);
        D2GAME_PACKETS_SendPacket0x8B(pPlayer, pOther);
        D2GAME_PACKETS_SendPacket0x8B(pOther, pPlayer);
        return true;
    }
    D2GAME_PACKETS_SendPacket0x8B(pPlayer, pOther);
    D2GAME_PACKETS_SendPacket0x8B(pOther, pPlayer);
    return false;
}
