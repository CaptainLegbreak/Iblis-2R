#include "D2Assert.h"

#include <string.h>
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2PlayerDataStrc
{
    unsigned int nMagic;                    // 0x00
    char p04[0x3C];
    void* p40;                              // 0x40
    unsigned int nKillerId;                 // 0x48
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int id;                        // 0x08
    int mode;                               // 0x0C
    char p10[0x78];
    D2StatListStrc* stats;                  // 0x88
    char p90[0x22];
    unsigned short nInteractType;           // 0xB2
    char pB4[0x4];
    D2UnitStrc* pInteract;                  // 0xB8
    char pC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
    char p168[0x55];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char p00[0x5658];
    unsigned int nFlags;                    // 0x5658
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppNearRooms;         // 0x00
    char p08[0x38];
    unsigned int nNearRooms;                // 0x40
    char p44[0x64];
    D2UnitStrc* pFirstUnit;                 // 0xA8
};
struct Relation_1403331D0
{
    unsigned int nUnitId;                   // 0x00
    unsigned int nFlags;                    // 0x04
};
#pragma pack(push, 1)
struct Packet_1403400B0
{
    unsigned char nId;                      // 0x00
    unsigned int nUnitId;                   // 0x01
    unsigned int nOwnerId;                  // 0x05
};
struct Message_8E
{
    unsigned char nId;                      // 0x00
    unsigned char nSubId;                   // 0x01
    int nKillerId;                          // 0x02
    int nUnitId;                            // 0x06
};
#pragma pack(pop)
struct PickUp_140336AA0
{
    void* pLeft;                            // 0x00
    bool bDone;                             // 0x08

    PickUp_140336AA0();
};
int sub_00000001402817F0(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001402817F0
// iblis: differs the same record under the type names this unit uses
int sub_000000014023C470(D2UnitStrc* pFirst, D2UnitStrc* pSecond, int nMask);   // 0x000000014023C470
D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x000000014032BC10
Relation_1403331D0* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0
PickUp_140336AA0 sub_0000000140336AA0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pCorpse);   // 0x0000000140336AA0
int sub_0000000140241CF0(void* pPlayerData, int nUnitId, int nKey);   // 0x0000000140241CF0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nType, int nUnitId);   // 0x00000001401F79B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140237A30(D2UnitStrc* pUnit);   // 0x0000000140237A30
void sub_000000014032A3A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
// iblis: differs the same record under the type names this unit uses
void sub_0000000140313AF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x0000000140313AF0
// iblis: differs the message goes through the callback's third argument, whose pointer type the sender does not know
void sub_000000014032D800(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800

struct Tables_1403400B0
{
    char p00[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1403400B0* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline Tables_1403400B0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}

__forceinline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[nState >> 5] & (1u << (nState & 31))) != 0;
        }
        return 0;
    }
}

__forceinline bool IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlagEx & 0x10000))
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline D2PlayerDataStrc* GetPlayerData(D2UnitStrc* pUnit)
{
    D2PlayerDataStrc* pData = static_cast<D2PlayerDataStrc*>(sub_0000000140236970(pUnit));
    if (pData && pData->nMagic == 0x1020304)
        return pData;
    return nullptr;
}

inline unsigned int GetKillerId(D2UnitStrc* pUnit)
{
    unsigned int nId = 0xFFFFFFFF;
    D2PlayerDataStrc* pData = static_cast<D2PlayerDataStrc*>(sub_0000000140236970(pUnit));
    if (pData && pData->nMagic == 0x1020304)
        nId = pData->nKillerId;
    return nId;
}

inline void* GetP40(D2UnitStrc* pUnit)
{
    D2PlayerDataStrc* pData = static_cast<D2PlayerDataStrc*>(sub_0000000140236970(pUnit));
    if (pData && pData->nMagic == 0x1020304)
        return pData->p40;
    return nullptr;
}

__forceinline D2UnitStrc* GetPlayer(D2GameStrc* pGame, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc* pResult = nullptr;
    D2UnitStrc** ppBucket = sub_000000014032BC10(0, pGame, nUnitId);
    if (ppBucket)
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
            if (pUnit->id == nUnitId)
                return pUnit;
    return nullptr;
}

__forceinline D2UnitStrc* GetPlayer2(D2GameStrc* pGame, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc* pResult = nullptr;
    D2UnitStrc** ppBucket = sub_000000014032BC10(0, pGame, nUnitId);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitId)
            {
                pResult = pUnit;
                break;
            }
        }
    }
    return pResult;
}

inline D2UnitStrc* FirstUnit(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return pRoom->pFirstUnit;
}

inline D2UnitStrc* NextUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pRoomNext;
}

inline int GetType(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->dwUnitType;
}

inline unsigned int GetId(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->id;
}

inline int GetUnitId(D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void RemoveCorpse(D2UnitStrc* pOwner, int nUnitId)
{
    void* pData = sub_0000000140236970(pOwner);
    sub_0000000140241CF0(pData, nUnitId, 1);
}

inline void Redraw(D2UnitStrc* pUnit, int nUnitId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    sub_00000001401F79B0(pRoom, 0, nUnitId);
}

__forceinline D2UnitStrc* FindNearPlayer(D2UnitStrc* pNear, unsigned int nUnitId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pNear);
    D2_ASSERT(pRoom);
    D2ActiveRoomStrc** ppRooms = pRoom->ppNearRooms;
    unsigned int nRooms = pRoom->nNearRooms;
    D2UnitStrc* pFound = nullptr;
    for (unsigned int i = 0; i < nRooms && !pFound; ++i)
    {
        for (D2UnitStrc* pUnit = FirstUnit(ppRooms[i]); pUnit && !pFound; pUnit = pUnit->pRoomNext)
        {
            if (GetType(pUnit) == 0 && pUnit->id == nUnitId)
                pFound = pUnit;
        }
    }
    return pFound;
}

__forceinline int MayLoot(D2UnitStrc* pOwner, D2UnitStrc* pPlayer)
{
    Relation_1403331D0* pRelation = sub_00000001403331D0(pOwner, pPlayer);
    if (pOwner == pPlayer)
        return false;
    if (!pRelation)
        return false;
    return pRelation->nFlags & 1;
}

__forceinline void SendCorpse(D2GameStrc* pGame, int nKillerId, int nUnitId)
{
    Message_8E tMessage;
    tMessage.nId = 0x8E;
    tMessage.nSubId = 0;
    tMessage.nKillerId = nKillerId;
    tMessage.nUnitId = nUnitId;
    sub_000000014032D800(pGame, sub_0000000140313AF0, &tMessage);
}

inline void SetInteract(D2UnitStrc* pUnit, unsigned short nType)
{
    pUnit->nInteractType = nType;
    pUnit->pInteract = pUnit;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline Packet_1403400B0 Read(const Packet_1403400B0* p, int nSize) { return *p; }
// 0: refused, 1: something was left, 2: took everything
__forceinline bool TakeAll(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pCorpse, void** ppLeft)
{
    const PickUp_140336AA0 tPickUp = sub_0000000140336AA0(pGame, pPlayer, pCorpse);
    if (!tPickUp.bDone)
        return 0;
    *ppLeft = tPickUp.pLeft;
    return 1;
}

__forceinline void Finish(D2GameStrc* pGame, D2UnitStrc* pCorpse, unsigned int nOwnerId)
{
    RemoveCorpse(GetPlayer2(pGame, nOwnerId), GetUnitId(pCorpse));
    Redraw(pCorpse, GetUnitId(pCorpse));
    SendCorpse(pGame, nOwnerId, GetUnitId(pCorpse));
    sub_0000000140237A30(pCorpse);
    sub_000000014032A3A0(pGame, pCorpse);
}

// Handles a player's request to take what lies on a corpse: the corpse has to be near, dead and either the player's own
// or one whose owner allows it. Returns 0 when done, 1 when refused, 4 when too far away.
// 0x00000001403400B0
int sub_00000001403400B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1403400B0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1403400B0));
    const Packet_1403400B0 tPacket = *pPacket;
    if (IsDead(pPlayer))
        return 1;
    if (CheckState(pPlayer, 54))
        return 1;
    if (GetP40(pPlayer))
        return 1;
    D2UnitStrc* pCorpse = FindNearPlayer(pPlayer, tPacket.nUnitId);
    if (!pCorpse)
        return 1;
    if (!(pCorpse->dwFlagEx & 2))
        return 1;
    if (sub_00000001402817F0(pPlayer, pCorpse) > 50u)
        return 1;
    if (!IsDead(pCorpse))
        return 1;
    if (!CheckState(pCorpse, 7))
        return 1;
    if (sub_00000001402817F0(pPlayer, pCorpse) > 8u || sub_000000014023C470(pPlayer, pCorpse, 0x804))
        return 4;
    const unsigned int nOwnerId = GetKillerId(pCorpse);
    if (nOwnerId != tPacket.nOwnerId)
        return 1;
    if (nOwnerId != pPlayer->id)
    {
        if (!(pGame->nFlags & 0x800))
            return 1;
        if (!MayLoot(GetPlayer(pGame, nOwnerId), pPlayer))
            return 1;
    }
    void* pLeft;
    if (!TakeAll(pGame, pPlayer, pCorpse, &pLeft))
        return 1;
    if (pLeft)
        SetInteract(pPlayer, 24);
    else { Finish(pGame, pCorpse, nOwnerId);
    SetInteract(pPlayer, 100); }
    return 0;
}
