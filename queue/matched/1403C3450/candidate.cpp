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
struct D2UnitStrc;
struct Slot_1403BE520;
struct D2MercDataStrc
{
    unsigned short nName;                   // 0x00
    int nSeed;                              // 0x04
    int bHired;                             // 0x08
    int bAvailable;                         // 0x0C
};
struct MercSpan
{
    D2MercDataStrc* p;                      // 0x00
    unsigned long long n;                   // 0x08
};
struct D2NpcRecordStrc
{
    short nNPC;                             // 0x00
    char unk0x02[0x16];
    MercSpan tMercs;                        // 0x18
    char unk0x28[0x50];
};
struct NpcSpan
{
    D2NpcRecordStrc* p;                     // 0x00
    unsigned long long n;                   // 0x08
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
    char unk0x3630[0x208];
    NpcSpan tNpcs;                          // 0x3838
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
    char unk0x18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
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
    char unk0x02[0x5];
    unsigned char bMercenaries;             // 0x07
    char unk0x08[0x2];
    unsigned char nMercAct;                 // 0x0A
    char unk0x0B[0x11];
};
extern Row g_00000001419EEB50[43];   // 0x00000001419EEB50
struct Record_1402B5AA0
{
    char unk0x00[0x8];
    int nClassId;                           // 0x08
};
struct Record_1402B5C90
{
    char unk0x00[0x14C];
    unsigned short wFirst;                  // 0x14C
    unsigned short wLast;                   // 0x14E
};
struct D2MercInitStrc
{
    int nId;                                // 0x00
    int nLevel;                             // 0x04
    char unk0x08[0x28];
};
#pragma pack(push, 1)
struct D2GSPacketSrv50
{
    unsigned char nHeader;                  // 0x00
    unsigned short nQuestId;                // 0x01
    unsigned short nParams[6];              // 0x03
};
#pragma pack(pop)
struct Game;
struct Unit;
struct Owner_1403BE520;
struct Request_1403BE520;
struct D2MercNameStrc;
void sub_00000001403BB960(Owner_1403BE520* pOwner, unsigned short nId, Request_1403BE520* pRequest);   // 0x00000001403BB960
void sub_00000001403BE520(Owner_1403BE520* pOwner, short nId, Request_1403BE520* pRequest);   // 0x00000001403BE520
Unit* sub_0000000140365500(Game*, Unit*, int, int);   // 0x0000000140365500
Record_1402B5C90* sub_00000001402B5C90(unsigned char nVersion, int bHigh, int nId, int nLevel);   // 0x00000001402B5C90
int sub_00000001402D4EF0(int bExpansion, D2UnitStrc* pPlayer, int nSeed, unsigned char nAct, int nDifficulty, D2MercInitStrc* pInit);   // 0x00000001402D4EF0
Record_1402B5AA0* sub_00000001402B5AA0(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x00000001402B5AA0
void* sub_0000000140430680(D2GameStrc*, D2UnitStrc*, int, int, int, short);   // 0x0000000140430680
void MONSTERAI_AssignHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pMerc, unsigned short nId, D2MercNameStrc* pName, int bDead);   // 0x000000014039E390

inline D2NpcRecordStrc* SUNITPROXY_GetNpcRecordFromClassId(D2GameStrc* pGame, short nNpc)
{
    D2NpcRecordStrc* pList = pGame->tNpcs.p;
    for (int i = 0; i < pGame->tNpcs.n; ++i)
    {
        if (pList[i].nNPC == nNpc)
            return &pList[i];
    }
    D2_ASSERT(nNpc);
    return nullptr;
}
inline Row* SUNITNPC_GetTableEntry(short nNpc)
{
    Row* pEntry = nullptr;
    for (int i = 0; i < 43; ++i)
    {
        if (pEntry)
            break;
        if (g_00000001419EEB50[i].id == nNpc)
            pEntry = &g_00000001419EEB50[static_cast<unsigned int>(i)];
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
inline void SUNITNPC_RefreshHirelingRoster(D2GameStrc* pGame, short nNpc, D2NpcRecordStrc* pNpc)
{
    sub_00000001403BE520(reinterpret_cast<Owner_1403BE520*>(pGame), nNpc, reinterpret_cast<Request_1403BE520*>(pNpc));
}
inline Target_14035EB80* SUNIT_GetClient(const D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}
inline void D2GAME_SendPacket0x50(Target_14035EB80* pClient, const D2GSPacketSrv50& tFrom)
{
    D2GSPacketSrv50 tPacket = tFrom;
    D2GAME_SendPacket(pClient, tPacket);
}

// Hires a mercenary of a townsperson for the player: the first name of its list that is there to be had.
// 0x00000001403C3450
void D2GAME_NPC_AssignMercenary(D2GameStrc* pGame, D2UnitStrc* pPlayer, short nVendorId)
{
    D2NpcRecordStrc* pNpc = SUNITPROXY_GetNpcRecordFromClassId(pGame, nVendorId);
    Row* pEntry = SUNITNPC_GetTableEntry(nVendorId);
    if (!pEntry || !pEntry->bMercenaries || !pNpc)
        return;
    if (!pNpc->tMercs.n)
        sub_00000001403BB960(reinterpret_cast<Owner_1403BE520*>(pGame), nVendorId, reinterpret_cast<Request_1403BE520*>(pNpc));
    const unsigned long long nMercs = pNpc->tMercs.n;
    D2MercDataStrc* pMerc = pNpc->tMercs.p;
    if (!nMercs)
        return;
    if (pGame->nItemsTxtVersion != 1)
    {
        if (PLAYERPETS_GetHireling(pGame, pPlayer))
        {
            SUNITNPC_RefreshHirelingRoster(pGame, nVendorId, pNpc);
            return;
        }
    }
    else if (sub_0000000140365500(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pPlayer), 7, 0))
    {
        return;
    }
    Record_1402B5C90* pHirelingTxt = sub_00000001402B5C90(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, nVendorId, pGame->nSlot);
    D2_ASSERT(pHirelingTxt);
    const int nNameFirst = pHirelingTxt->wFirst;
    const int nNameLast = pHirelingTxt->wLast;
    const int nCount = nNameLast - nNameFirst + 1;
    int bFound = 0;
    int nIndex = 0;
    int nName = nNameFirst;
    while (nName <= nNameLast)
    {
        nIndex = nName - nNameFirst;
        if (nIndex >= nCount)
            break;
        if (pMerc[nIndex].bHired == 1)
        {
            ++nName;
            continue;
        }
        if (pMerc[nIndex].bAvailable == 1)
        {
            bFound = 1;
            break;
        }
        ++nName;
    }
    pMerc += nIndex;
    D2MercInitStrc tInit;
    if (!sub_00000001402D4EF0(pGame->nItemsTxtVersion != 1, pPlayer, pMerc->nSeed, pEntry->nMercAct, pGame->nSlot, &tInit))
        return;
    Record_1402B5AA0* pRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, tInit.nId, tInit.nLevel);
    if (!pRecord)
        return;
    const int nClassId = pRecord->nClassId;
    D2_ASSERT(nClassId != -1);
    if (bFound)
    {
        D2GSPacketSrv50 tPacket = {};
        tPacket.nHeader = 0x50;
        tPacket.nQuestId = 2;
        tPacket.nParams[0] = pMerc->nName;
        pMerc->bHired = 1;
        D2GAME_SendPacket0x50(SUNIT_GetClient(pPlayer), tPacket);
        void* pUnit = sub_0000000140430680(pGame, pPlayer, nClassId, 1, 4, 0);
        if (!pUnit)
        {
            pUnit = sub_0000000140430680(pGame, pPlayer, nClassId, 1, 6, 0);
            if (!pUnit)
            {
                pUnit = sub_0000000140430680(pGame, pPlayer, nClassId, 1, 12, 0);
                if (!pUnit)
                    return;
            }
        }
        MONSTERAI_AssignHireling(pGame, pPlayer, static_cast<D2UnitStrc*>(pUnit), 0xFFFF, reinterpret_cast<D2MercNameStrc*>(pMerc), 0);
    }
    SUNITNPC_RefreshHirelingRoster(pGame, nVendorId, pNpc);
}
