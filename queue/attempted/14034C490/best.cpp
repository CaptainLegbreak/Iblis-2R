#include "D2Assert.h"
#include <cstring>

struct StatRecord;
struct Record_1400F94C0;
struct StatList
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xB10];
    unsigned int StateFlags[8];             // 0xB30
};
struct D2ClientStrc
{
    int nClientId;                          // 0x00
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x70];
    StatList* stats;                        // 0x088
    char unk0x090[0xC8];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x55];
    unsigned char tableIndex;               // 0x1BD
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x44];
    int nOwnerId;                           // 0x48
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned int sub_00000001402CACE0(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001402CACE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pOwner, int nKey, StatRecord* pInfo);   // 0x0000000140250F10
int sub_0000000140254590(D2UnitStrc* unit, int stat, unsigned short layer);   // 0x0000000140254590
void sub_00000001402544F0(D2UnitStrc* unit, int stat, int amount);   // 0x00000001402544F0
void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
int sub_0000000140283BB0(D2UnitStrc* unit);   // 0x0000000140283BB0
void* sub_000000014027D6D0(D2UnitStrc* pUnitArg);   // 0x000000014027D6D0
int sub_000000014033C780(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x000000014033C780

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(D2ClientStrc* pClient);   // 0x000000014035FA10

#pragma pack(push, 1)
struct UnitStatPacket
{
    unsigned char nCommand;                 // 0x00
    int nStat;                              // 0x01
    int nUnitId;                            // 0x05
    int nValue;                             // 0x09
};
struct Packet_14034C490
{
    unsigned char nId;                      // 0x00
    int nTargetId;                          // 0x01
    int nBankGold;                          // 0x05
    int nGold;                              // 0x09
    unsigned int nAmount;                   // 0x0D
};
#pragma pack(pop)

enum
{
    STAT_GOLD = 14,
    STAT_GOLDBANK = 15,
};

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->nUnitId : -1;
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : nullptr;
}

inline void SendUnitStat(D2ClientStrc* pClient, int nStat, int nUnitId, int nValue)
{
    UnitStatPacket tPacket;
    tPacket.nCommand = 0x20;
    tPacket.nStat = nStat;
    tPacket.nUnitId = nUnitId;
    tPacket.nValue = nValue;
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
    }
}

// The unit's value of a stat through its stat list and the stat's record (0 without either).
__forceinline int GetStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStatList, nStat << 16, (StatRecord*)pRecord);
}

// Adds to the gold or stashed gold; a result below zero or over the limit (a player's inventory limit, 2,500,000
// in the stash) empties it instead.
__forceinline void AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nNew = sub_0000000140254590(pUnit, nStat, 0) + nValue;
    if (nNew < 0)
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
    else if (pUnit->dwUnitType == 0 && nNew > (nStat == STAT_GOLD ? sub_0000000140283BB0(pUnit) : 2500000))
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
    else
        sub_00000001402544F0(pUnit, nStat, nValue);
}

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    const unsigned char nVersion = pUnit->tableIndex;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->dwFlags < 0 &&
           (pUnit->stats->StateFlags[nState >> 5] & (1u << (nState & 31)));
}

inline int INVENTORY_GetOwnerId(Inventory* pInventory)
{
    if (!pInventory)
        return -1;
    if (pInventory->signature != 0x1020304)
        return -1;
    return pInventory->nOwnerId;
}

inline bool UNITS_IsObject(D2UnitStrc* pUnit, int nClassId)
{
    D2_ASSERT(pUnit);
    return pUnit->dwUnitType == 2 && pUnit->dwClassId == nClassId;
}

// A player's stash (object 0x10B) near the unit, in its room or the rooms next to it.
inline D2UnitStrc* FindStash(D2UnitStrc* pPlayer)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    D2_ASSERT(pRoom);
    D2UnitStrc* pStash = nullptr;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
    const unsigned int nRooms = pRoom->nNumRooms;
    for (unsigned int i = 0; i < nRooms && !pStash; ++i)
    {
        D2_ASSERT(ppRooms[i]);
        for (D2UnitStrc* pUnit = ppRooms[i]->pUnitFirst; pUnit && !pStash; pUnit = pUnit->pRoomNext)
        {
            if (UNITS_IsObject(pUnit, 0x10B) && sub_00000001402CACE0(pUnit, pPlayer) <= 50)
                pStash = pUnit;
        }
    }
    return pStash;
}

// Client packet: moves gold between the player and a stash, the player's own or that of someone they trade with.
// 0x000000014034C490
int sub_000000014034C490(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_14034C490* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14034C490));
    Packet_14034C490 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    if (!FindStash(pPlayer))
        return 1;

    D2UnitStrc* pTarget = pPlayer;
    if (tPacket.nTargetId != UNITS_GetUnitId(pPlayer))
    {
        if (pGame->nVersion == 1)
            return 1;
        pTarget = SUNIT_GetServerUnit(pGame, 0, tPacket.nTargetId);
        if (!pTarget)
            return 1;
        switch (pTarget->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            break;
        default:
            return 1;
        }
        if (!STATES_CheckState(pTarget, 186))
            return 1;
        if (INVENTORY_GetOwnerId((Inventory*)sub_000000014027D6D0(pTarget)) != UNITS_GetUnitId(pPlayer))
            return 1;
    }

    if (GetStat(pTarget, STAT_GOLDBANK) != tPacket.nBankGold)
        return 1;
    if (GetStat(pPlayer, STAT_GOLD) != tPacket.nGold)
        return 1;

    unsigned int nAmount;
    bool bTake;
    if (tPacket.nAmount > 0x7FFFFFFF)
    {
        nAmount = ~tPacket.nAmount + 1;
        bTake = true;
    }
    else
    {
        nAmount = tPacket.nAmount + 1;
        bTake = false;
    }
    D2_ASSERT(nAmount != 0);
    if (nAmount > 0x7FFFFFFF)
        return 1;
    if (pTarget != pPlayer)
    {
        switch (sub_000000014033C780(nullptr /* never read; the original value isn't known */, pPlayer, pTarget, 4, bTake))
        {
        case 1:
        case 2:
            return 1;
        case 3:
            D2_ASSERT(false);
        case 4:
            return 1;
        }
    }
    if (bTake)
    {
        if (nAmount > (unsigned int)tPacket.nGold)
            return 1;
        if ((int)nAmount > 2500000 - GetStat(pTarget, STAT_GOLDBANK))
            return 1;
    }
    else
    {
        if (nAmount > (unsigned int)tPacket.nBankGold)
            return 1;
        const int nGold = GetStat(pPlayer, STAT_GOLD);
        if (nAmount > (unsigned int)(sub_0000000140283BB0(pPlayer) - nGold))
            return 1;
    }

    AddGold(pTarget, STAT_GOLDBANK, bTake ? nAmount : -(int)nAmount);
    AddGold(pPlayer, STAT_GOLD, bTake ? -(int)nAmount : nAmount);
    if (pTarget != pPlayer)
        SendUnitStat(SUNIT_GetClient(pPlayer), STAT_GOLDBANK, UNITS_GetUnitId(pTarget), GetStat(pTarget, STAT_GOLDBANK));
    return 0;
}
