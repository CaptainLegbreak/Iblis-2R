#include "D2Assert.h"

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
struct Target_14035EB80
{
    int nId;
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
template<class T>
inline void D2GAME_SendPacket(Target_14035EB80* pTarget, const T& tPacket)
{
    if (!pTarget)
        return;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}
struct StatList;
struct StatRecord;
struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2PetNodeStrc
{
    char unk0x00[0x4];
    int nPetId;                             // 0x04
};
struct Record_140362190
{
    D2PetNodeStrc* pFirstPet;               // 0x00
    char unk0x08[0x18];
};
struct D2PlayerDataStrc
{
    char unk0x00[0x98];
    Record_140362190** pPetList;            // 0x98
    char unk0xA0[0x50];
    Target_14035EB80* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x18[0x70];
    StatList* stats;                        // 0x088
    char unk0x90[0x94];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x30];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x00[0x1300];
    int nPetTypeCount;                           // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
// What each townsperson offers.
struct Row
{
    short id;                               // 0x00
    char unk0x02[0x2];
    unsigned char bHealer;                  // 0x04
    char unk0x05[0x17];
};
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50
struct D2PetInfo_363FA0
{
    char unk0x00[0x4];
    int nSeed;                              // 0x04
    int hireling;                           // 0x08
};
struct Holder
{
    D2UnitStrc** ppUnit;                    // 0x00
    bool bChanged;                          // 0x08
};
#pragma pack(push, 1)
struct D2GSPacketSrv9B
{
    unsigned char nHeader;                  // 0x00
    unsigned short nName;                   // 0x01
    int nCost;                              // 0x03
};
#pragma pack(pop)
struct Game;
struct Unit;
struct Unit_363FA0;
void sub_0000000140357DC0(Holder* pHolder);   // 0x0000000140357DC0
// iblis: differs the definition names only the unit it reads through the holder
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
Unit* sub_0000000140365500(Game*, Unit*, int, int);   // 0x0000000140365500
D2PetInfo_363FA0* sub_0000000140363FA0(Unit_363FA0* unit, int guid);   // 0x0000000140363FA0
unsigned int MONSTERS_GetHirelingResurrectionCost(D2UnitStrc* pHireling, int bExpansion, int nHirelingId);   // 0x00000001402D5190
int sub_00000001403BD5F0(void* pGame, D2UnitStrc* pUnit, int nAmount);   // 0x00000001403BD5F0
void UNITS_ChangeAnimMode(Unit*, int);   // 0x000000014027F320
int STATLIST_GetMaxLifeFromUnit(Unit* unit);   // 0x0000000140256210
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void SUNITNPC_ResurrectHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet);   // 0x00000001403BE620
void sub_000000014035E3C0(Target_14035EB80*, void*, unsigned char, int, int, unsigned char);   // 0x000000014035E3C0

inline Unit* AsUnit(D2UnitStrc* pUnit) { return reinterpret_cast<Unit*>(pUnit); }
inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline Row* SUNITNPC_GetTableEntry(int nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43 && !pEntry; ++i)
    {
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[i];
    }
    return pEntry;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
// Its body in view (non-original): the link knew that it leaves r8 alone.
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
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}
inline D2UnitStrc* PLAYERPETS_GetHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (!pPlayerData)
        return nullptr;
    Record_140362190* pRecord = nullptr;
    if (DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nPetTypeCount > 7 && pPlayerData->pPetList)
        pRecord = &(*pPlayerData->pPetList)[7];
    if (!pRecord || !pRecord->pFirstPet)
        return nullptr;
    return SUNIT_GetServerUnit(pGame, 1, pRecord->pFirstPet->nPetId);
}
inline Target_14035EB80* SUNIT_GetClient(const D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
// Tells the player's client what gold it has when a purchase comes to nothing.
struct GoldGuard
{
    Holder t;

    GoldGuard(D2UnitStrc*& pUnit)
    {
        t.ppUnit = &pUnit;
        t.bChanged = true;
    }
    ~GoldGuard() { sub_0000000140357DC0(&t); }
};
inline void D2GAME_PACKETS_SendPacket0x9B(Target_14035EB80* pClient, unsigned short nName, int nCost)
{
    D2GSPacketSrv9B tPacket;
    tPacket.nHeader = 0x9B;
    tPacket.nName = nName;
    tPacket.nCost = nCost;
    D2GAME_SendPacket(pClient, tPacket);
}

__forceinline void D2GAME_NPC_SendGold(D2UnitStrc* pPlayer, unsigned char nCode, int nItemId)
{
    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
    Target_14035EB80* pClient = SUNIT_GetClient(pPlayer);
    sub_000000014035E3C0(pClient, nullptr, nCode, nGold, nItemId, 0);
}

__forceinline void D2GAME_NPC_SendGold2(D2UnitStrc* const& pPlayer, unsigned char nCode, int nItemId)
{
    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
    Target_14035EB80* pClient = SUNIT_GetClient(pPlayer);
    sub_000000014035E3C0(pClient, nullptr, nCode, nGold, nItemId, 0);
}

// Revives a player's dead hireling at a healer for its price; 0 when it was done.
// 0x00000001403C0920
int D2GAME_NPC_ResurrectMerc(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc, int nHirelingSeed, unsigned int nCost)
{
    {
    GoldGuard tGuard(pPlayer);
    if (pNpc && pGame->nItemsTxtVersion != 1)
    {
        const int nNpcClass = pNpc->dwClassId;
        Row* pEntry = SUNITNPC_GetTableEntry(nNpcClass);
        if (pEntry && pEntry->bHealer && !sub_0000000140365500(reinterpret_cast<Game*>(pGame), AsUnit(pPlayer), 7, 0))
        {
            D2UnitStrc* pHireling = PLAYERPETS_GetHireling(pGame, pPlayer);
            if (pHireling)
            {
                D2PetInfo_363FA0* pPetInfo = sub_0000000140363FA0(reinterpret_cast<Unit_363FA0*>(pPlayer), pHireling->id);
                if (pPetInfo && pPetInfo->nSeed == nHirelingSeed && nCost - 1 <= 0x7FFFFFFE && nCost == MONSTERS_GetHirelingResurrectionCost(pHireling, pGame->nItemsTxtVersion != 1, pPetInfo->hireling))
                {
                    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
                    const int nStash = STATLIST_UnitGetStatValue(pPlayer, 15, 0);
                    tGuard.t.bChanged = false;
                    if (nGold >= 0 && nStash >= 0 && 0x7FFFFFFF - nGold >= nStash && nCost <= static_cast<unsigned int>(nGold + nStash))
                    {
                        // nullptr: the callee never reads it, and what the original passes is not known.
                        const int bPaid = sub_00000001403BD5F0(nullptr, pPlayer, nCost);
                        D2_ASSERT(bPaid);
                        pHireling->dwFlags &= 0xFFFEFFFF;
                        UNITS_ChangeAnimMode(AsUnit(pHireling), 1);
                        STATLIST_SetUnitStat(AsUnit(pHireling), 6, STATLIST_GetMaxLifeFromUnit(AsUnit(pHireling)), 0);
                        SUNITNPC_ResurrectHireling(pGame, pPlayer, pHireling);
                        D2GAME_PACKETS_SendPacket0x9B(SUNIT_GetClient(pPlayer), 0xFFFF, 0);
                        D2GAME_NPC_SendGold2(pPlayer, 5, pHireling->id);
                        goto done;
                    }
                    D2GAME_NPC_SendGold2(pPlayer, 12, -1);
                }
            }
        }
    }
    }
    return 1;
done:
    return 0;
}
