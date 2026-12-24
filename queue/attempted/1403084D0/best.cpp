#include "D2Assert.h"
#include <emmintrin.h>
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
struct ItemPosition;
ItemPosition* sub_0000000140243430(ItemPosition* pPosition);   // 0x0000000140243430
// iblis: differs the same object under the type this unit uses
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor.
    ItemPosition()
    {
        sub_0000000140243430(this);
    }
    ItemPosition(int nItemMode, int nItemPage, D2PathPointStrc tItemPoint, int nItemLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint = tItemPoint;
        nBodyLoc = nItemLoc;
    }
    ItemPosition(int nItemMode, int nItemPage, unsigned short nX, unsigned short nY, int nItemLoc)
    {
        nMode = nItemMode;
        nPage = nItemPage;
        tPoint.X = nX;
        tPoint.Y = nY;
        nBodyLoc = nItemLoc;
    }

    bool operator==(const ItemPosition& tOther) const
    {
        return nMode == tOther.nMode && nBodyLoc == tOther.nBodyLoc && nPage == tOther.nPage && tPoint.X == tOther.tPoint.X
            && tPoint.Y == tOther.tPoint.Y;
    }
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x40];
    unsigned char nPrevPage;                // 0x5C
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2ClientStrc
{
    int nId;                                // 0x000
    char unk0x004[0x59C];
    unsigned char bSwitched;                // 0x5A0
};
// The skills chosen for the weapons in hand and those on the other side.
struct D2PlayerDataStrc
{
    char unk0x00[0xC4];
    int nLeftSkill;                         // 0xC4
    int nRightSkill;                        // 0xC8
    int nLeftSkillOwner;                    // 0xCC
    int nRightSkillOwner;                   // 0xD0
    int nSwitchLeftSkill;                   // 0xD4
    int nSwitchRightSkill;                  // 0xD8
    int nSwitchLeftSkillOwner;              // 0xDC
    int nSwitchRightSkillOwner;             // 0xE0
    char unk0xE4[0x0C];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    char unk0x08[0x3C];
    int nOwnerId;                           // 0x44
};
struct D2SkillListStrc
{
    char unk0x00[0x08];
    D2SkillStrc* pRightSkill;               // 0x08
    D2SkillStrc* pLeftSkill;                // 0x10
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    union
    {
        D2ItemDataStrc* pItemData;          // 0x010
        D2PlayerDataStrc* pPlayerData;      // 0x010
    };
    char unk0x018[0x70];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char tableIndex;               // 0x1BD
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

__declspec(noalias) bool sub_00000001402D7E10(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x00000001402D7E10
// iblis: differs the same object under the type this unit uses
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540


struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF1C];
    int nSkills;                            // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_140214DE0
{
    char unk0x000[0x1BD];
    unsigned char b1BD;                     // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* pCursorItem;                      // 0x40
};
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Info;
struct Grid
{
    char unk0x00[0x18];
    D2UnitStrc** slots;                     // 0x18
};
Grid* INVENTORY_GetGrid(Inventory* pInventory, size_t nGrid, const Info* pInfo);   // 0x000000014023E110
struct SkillRecord
{
    char unk0x00[0x27];
    unsigned char nFlags27;                 // 0x27
    unsigned char nFlags28;                 // 0x28
};
SkillRecord* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
D2SkillStrc* sub_0000000140248AB0(D2UnitStrc* pUnit, int nSkillId, int nOwnerId);   // 0x0000000140248AB0
bool sub_000000014024AAB0(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x000000014024AAB0
void sub_0000000140249320(D2UnitStrc* pUnit, int nSkillId, int nOwnerId);   // 0x0000000140249320
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerGUID);   // 0x0000000140368060
void sub_0000000140309020(D2UnitStrc* pUnit);   // 0x0000000140309020

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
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
void sub_00000001403147B0(D2ClientStrc* pClient);   // 0x00000001403147B0

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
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
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    D2ItemDataStrc* pItemData = pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
    if (pItemData)
        pItemData->nPrevPage = nPage;
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline void SUNIT_MoveItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, const ItemPosition& tTo)
{
    sub_0000000140347120(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

inline bool IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->dwFlags & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : nullptr;
}

// The item worn at a body location, or nullptr.
__forceinline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, int nBodyLoc)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    if ((unsigned int)nBodyLoc >= 13)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pGrid)
        return nullptr;
    return pGrid->slots[nBodyLoc];
}

// non-original: -1 in a register, through a vector register that leaves no code.
__forceinline int Keep(int nValue)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(nValue));
}

__forceinline bool UNITS_IsOtherItemWorn(D2UnitStrc* pUnit, int nBodyLoc, const int& nItemId, int nNone)
{
    D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc((Inventory*)sub_0000000140236970(pUnit), nBodyLoc);
    if (pItem && nItemId == pItem->nUnitId)
        return false;
    if (!pItem && nItemId == nNone)
        return false;
    return true;
}

inline int SKILLS_GetOwnerId(D2SkillStrc* pSkill)
{
    D2_ASSERT(pSkill);
    return pSkill->nOwnerId;
}

inline int SKILLS_GetSkillId(D2SkillStrc* pSkill)
{
    return pSkill ? pSkill->pSkillsTxt->nSkillId : 0;
}

// The places, ids and number of the items that change sides.
inline ItemPosition MakeBodyPosition(int nBodyLoc)
{
    ItemPosition tPosition(1, 0xFF, (unsigned short)nBodyLoc, 0, nBodyLoc);
    return tPosition;
}

inline void PLAYER_TakeSwitchRightSkill(D2UnitStrc* pUnit, int* pSkillId, int* pOwnerId, int nNone)
{
    if (pUnit->dwUnitType != 0)
    {
        *pSkillId = 0;
        *pOwnerId = nNone;
        return;
    }
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    *pSkillId = pPlayerData->nSwitchRightSkill;
    *pOwnerId = pPlayerData->nSwitchRightSkillOwner;
    pPlayerData->nRightSkill = 0;
    pPlayerData->nRightSkillOwner = nNone;
}

inline void PLAYER_TakeSwitchLeftSkill(D2UnitStrc* pUnit, int* pSkillId, int* pOwnerId, int nNone)
{
    if (pUnit->dwUnitType != 0)
    {
        *pSkillId = 0;
        *pOwnerId = nNone;
        return;
    }
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    *pSkillId = pPlayerData->nSwitchLeftSkill;
    *pOwnerId = pPlayerData->nSwitchLeftSkillOwner;
    pPlayerData->nLeftSkill = 0;
    pPlayerData->nLeftSkillOwner = nNone;
}

inline void PLAYER_KeepLeftSkill(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 0)
        return;
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    D2SkillStrc* pSkill = pUnit->pSkills->pLeftSkill;
    pPlayerData->nSwitchLeftSkill = SKILLS_GetSkillId(pSkill);
    pPlayerData->nSwitchLeftSkillOwner = SKILLS_GetOwnerId(pSkill);
}

inline void PLAYER_KeepRightSkill(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 0)
        return;
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    D2_ASSERT(pPlayerData);
    D2SkillStrc* pSkill = pUnit->pSkills->pRightSkill;
    pPlayerData->nSwitchRightSkill = SKILLS_GetSkillId(pSkill);
    pPlayerData->nSwitchRightSkillOwner = SKILLS_GetOwnerId(pSkill);
}

inline void PLAYER_RestoreSkills(D2UnitStrc* pUnit, int nRightSkill, int nRightOwner, int nLeftSkill, int nLeftOwner)
{
    D2_ASSERT(Keep(pUnit->dwUnitType) == 0);
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    pPlayerData->nRightSkill = nRightSkill;
    pPlayerData->nRightSkillOwner = nRightOwner;
    pPlayerData->nLeftSkill = nLeftSkill;
    pPlayerData->nLeftSkillOwner = nLeftOwner;
}

inline SkillRecord* SKILLS_GetRecord(D2UnitStrc* pUnit, int nSkillId)
{
    const unsigned char nVersion = pUnit->tableIndex;
    if (nSkillId < 0 || nSkillId >= GetTables(nVersion)->nSkills)
        return nullptr;
    return sub_0000000140067390(nVersion, nSkillId);
}

#pragma pack(push, 1)
struct Packet0x97
{
    unsigned char nCommand;                 // 0x00
};
struct Packet0x23
{
    unsigned char nCommand;                 // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char bRight;                   // 0x06
    unsigned short nSkillId;                // 0x07
    int nOwnerId;                           // 0x09
};
#pragma pack(pop)

template<class T>
inline void SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
}

inline void SendSwitched(D2ClientStrc* pClient)
{
    Packet0x97 tPacket;
    tPacket.nCommand = 0x97;
    if (pClient)
        SendPacket(pClient, tPacket);
}

inline void SendRightSkill(D2ClientStrc* pClient, D2UnitStrc* pUnit, int nSkillId, int nOwnerId)
{
    Packet0x23 tPacket;
    tPacket.nCommand = 0x23;
    tPacket.nUnitType = (unsigned char)pUnit->dwUnitType;
    tPacket.nUnitId = pUnit->nUnitId;
    tPacket.bRight = 1;
    tPacket.nSkillId = (unsigned short)nSkillId;
    tPacket.nOwnerId = nOwnerId;
    if (pClient)
        SendPacket(pClient, tPacket);
}

// Whether a player may put the skill on the button.
inline bool IsRightSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (pUnit->dwUnitType != 0)
        return true;
    SkillRecord* pRecord = SKILLS_GetRecord(pUnit, nSkillId);
    return pRecord && (pRecord->nFlags27 & 0x40) != 0;
}

// Whether a player may put the skill on the button.
inline bool IsLeftSkill(D2UnitStrc* pUnit, int nSkillId)
{
    if (pUnit->dwUnitType != 0)
        return true;
    SkillRecord* pRecord = SKILLS_GetRecord(pUnit, nSkillId);
    return pRecord && (pRecord->nFlags28 & 0x80u) != 0;
}

#pragma pack(push, 1)
struct Packet_1403084D0
{
    unsigned char nId;                      // 0x00
    int nLeftHandId;                        // 0x01
    int nRightHandId;                       // 0x05
    int nSwitchLeftId;                      // 0x09
    int nSwitchRightId;                     // 0x0D
    int nRightSkillOwner;                   // 0x11
    int nLeftSkillOwner;                    // 0x15
    unsigned short nRightSkill;             // 0x19
    unsigned short nLeftSkill;              // 0x1B
    unsigned char bSwitched;                // 0x1D
};
#pragma pack(pop)

struct ItemIds_1403084D0
{
    int aIds[4];
};

// Client packet: the player changes to the other set of weapons.
// 0x00000001403084D0
int sub_00000001403084D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1403084D0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1403084D0));
    Packet_1403084D0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    size_t nCount = 0;
    ItemIds_1403084D0 tItemIds;
    ItemPosition aFrom[4];
    ItemPosition aTo[4];
    if (pGame->nVersion == 1 || IsDead(pPlayer))
        return 1;
    if (pPlayer->pSkills && pPlayer->pSkills->pUsedSkill)
        return 1;
    if (CheckState(pPlayer, 54))
        return 1;
    if (SUNIT_GetClient(pPlayer)->bSwitched != tPacket.bSwitched)
        return 1;
    const int nNone = -1;
    if (UNITS_IsOtherItemWorn(pPlayer, 5, tPacket.nLeftHandId, nNone))
        return 1;
    if (UNITS_IsOtherItemWorn(pPlayer, 4, tPacket.nRightHandId, nNone))
        return 1;
    if (UNITS_IsOtherItemWorn(pPlayer, 12, tPacket.nSwitchLeftId, nNone))
        return 1;
    if (UNITS_IsOtherItemWorn(pPlayer, 11, tPacket.nSwitchRightId, nNone))
        return 1;
    if (SKILLS_GetOwnerId(pPlayer->pSkills->pRightSkill) != tPacket.nRightSkillOwner
        || SKILLS_GetSkillId(pPlayer->pSkills->pRightSkill) != tPacket.nRightSkill)
        return 1;
    if (SKILLS_GetOwnerId(pPlayer->pSkills->pLeftSkill) != tPacket.nLeftSkillOwner
        || SKILLS_GetSkillId(pPlayer->pSkills->pLeftSkill) != tPacket.nLeftSkill)
        return 1;

    if (tPacket.nLeftHandId != nNone)
    {
        aFrom[nCount] = MakeBodyPosition(5);
        aTo[nCount] = MakeBodyPosition(12);
        tItemIds.aIds[nCount] = tPacket.nLeftHandId;
        ++nCount;
    }
    if (tPacket.nRightHandId != nNone)
    {
        aFrom[nCount] = MakeBodyPosition(4);
        aTo[nCount] = MakeBodyPosition(11);
        tItemIds.aIds[nCount] = tPacket.nRightHandId;
        ++nCount;
    }
    if (tPacket.nSwitchLeftId != nNone)
    {
        aFrom[nCount] = MakeBodyPosition(12);
        aTo[nCount] = MakeBodyPosition(5);
        tItemIds.aIds[nCount] = tPacket.nSwitchLeftId;
        ++nCount;
    }
    if (tPacket.nSwitchRightId != nNone)
    {
        aFrom[nCount] = MakeBodyPosition(11);
        aTo[nCount] = MakeBodyPosition(4);
        tItemIds.aIds[nCount] = tPacket.nSwitchRightId;
        ++nCount;
    }

    int nRightOwner;
    int nRightSkill;
    int nLeftOwner;
    int nLeftSkill;
    PLAYER_TakeSwitchRightSkill(pPlayer, &nRightSkill, &nRightOwner, nNone);
    PLAYER_TakeSwitchLeftSkill(pPlayer, &nLeftSkill, &nLeftOwner, nNone);
    PLAYER_KeepLeftSkill(pPlayer);
    PLAYER_KeepRightSkill(pPlayer);
    if (nCount && !sub_00000001402D7E10(pPlayer, aFrom, aTo, tItemIds.aIds, nCount))
    {
        PLAYER_RestoreSkills(pPlayer, nRightSkill, nRightOwner, nLeftSkill, nLeftOwner);
        return 1;
    }
    if (nCount)
    {
        for (size_t i = 0; i < nCount; ++i)
        {
            D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, tItemIds.aIds[i]);
            ITEMS_SetItemFlag(pItem, 0x4000, 0);
            SUNIT_MoveItem(pGame, pPlayer, pItem, aTo[i].nBodyLoc < 11 ? 0x41 : 0x81, 0x200000, aTo[i]);
        }
        sub_0000000140262540(pPlayer);
        SUNIT_SetUpdate(pPlayer);
    }

    SUNIT_GetClient(pPlayer)->bSwitched = tPacket.bSwitched == 0;
    if (pPlayer->dwUnitType == 0)
        SendSwitched(pPlayer->pPlayerData->pClient);
    if (sub_000000014024AAB0(pPlayer, sub_0000000140248AB0(pPlayer, nRightSkill, nRightOwner)) && IsRightSkill(pPlayer, nRightSkill)
        && nRightSkill != 5)
    {
        D2SkillStrc* pSkill = sub_0000000140248AB0(pPlayer, nRightSkill, nRightOwner);
        if (pSkill)
        {
            sub_0000000140249320(pPlayer, nRightSkill, nRightOwner);
            int nOwnerId = -1;
            if (pSkill->nOwnerId != -1)
                nOwnerId = pSkill->nOwnerId;
            if (pPlayer->dwUnitType == 0)
                SendRightSkill(pPlayer->pPlayerData->pClient, pPlayer, nRightSkill, nOwnerId);
        }
    }
    if (sub_000000014024AAB0(pPlayer, sub_0000000140248AB0(pPlayer, nLeftSkill, nLeftOwner)) && IsLeftSkill(pPlayer, nLeftSkill))
        D2GAME_AssignSkill(pPlayer, 0, nLeftSkill, nLeftOwner);
    sub_0000000140309020(pPlayer);
    return 0;
}
