#include "D2Assert.h"

struct D2ItemDataStrc;
struct RefCount_140236970;
struct D2ActiveRoomStrc;
struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2CoordStrc
{
    int nX;                                 // 0x000
    int nY;                                 // 0x004
};

struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
    char p008[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x020
};

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x000
    char p008[0x8];
    D2CoordStrc tCoord;                     // 0x010
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct Inventory;

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
    char p018[0xC];
    D2SeedStrc pSeed;                       // 0x024
    unsigned char nFX;                      // 0x02C
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    int dwLadder;                           // 0x108
    char p10C[0x64];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    char p180[0x10];
    D2DrlgActStrc** ppAct;                  // 0x190
    char p198[0x2040];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                          // 0x00C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x010
        D2ItemDataStrc* pItemData;          // 0x010
    };
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x50];
    Inventory* tInventory;                  // 0x090
    Inventory* pSharedInventory;            // 0x098
    RefCount_140236970* pInventoryRep;      // 0x0A0
    char p0A8[0xA];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x18];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;                // 0x128
    char p12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    void* pfStatusFilter;                   // 0x2F8
    void* pfActiveFilter;                   // 0x300
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180

struct D2OptionalBoolStrc
{
    unsigned char nValue;                   // 0x00
    bool bHasValue;                         // 0x01

    D2OptionalBoolStrc() : bHasValue(false) {}
    D2OptionalBoolStrc(unsigned char n)
    {
        bHasValue = true;
        nValue = n;
    }
};

void DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nCode, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs the same object under the type this unit uses

inline void QUESTS_DeleteItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    DeleteItem(pGame, pPlayer, dwCode, D2OptionalBoolStrc());
}

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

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
    virtual void Send(int nTarget, StringRange_140313930* pData);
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
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline int PATH_GetX(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosX : 0;
}

inline int PATH_GetY(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosY : 0;
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetX(pUnit->pDynamicPath);
        return 0;
    }
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetY(pUnit->pDynamicPath);
        return 0;
    }
}

void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

template <typename T>
inline void CLIENTS_SendPacket(D2ClientStrc* pClient, T* pPacket)
{
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { reinterpret_cast<const char*>(pPacket), reinterpret_cast<const char*>(pPacket + 1) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
    }
}

inline D2GameStrc* UNITS_GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}

#include <atomic>
struct D2OptionalByteStrc
{
    unsigned char nValue;                   // 0x000
    bool bHasValue;                         // 0x001
};
struct RefCount_140236970
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x008
    std::atomic<long> nWeaks;               // 0x00C
};
struct D2ItemDataStrc
{
    char p000[0x54];
    unsigned char nBodyLoc;                 // 0x054
    unsigned char nInvPage;                 // 0x055
    char p056[0x2];
    int nSocketPosition;                    // 0x058
    unsigned char nMovePage;                // 0x05C
};
struct D2CorpseStrc
{
    int unk0x00;                            // 0x000
    int nUnitId;                            // 0x004
    char p008[0x8];
    D2CorpseStrc* pNext;                    // 0x010
};
struct Inventory
{
    unsigned int signature;                 // 0x000
    char p004[0x4C];
    D2CorpseStrc* pFirstCorpse;             // 0x050
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x000
    unsigned short Y;                       // 0x002
};
#pragma pack(push, 1)
struct D2GSPacketSrv42
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x000
    int nPage;                              // 0x004
    D2PathPointStrc tPoint;                 // 0x008
    int nBodyLoc;                           // 0x00C
    ItemPosition(D2UnitStrc* pItem);
};

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    return pItem->pItemData;
}

inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->nInvPage;
    }
    return 0xFF;
}

__forceinline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4) return 0; D2ItemDataStrc* p = pItem->pItemData; return p ? p->nBodyLoc : 0;
}

inline ItemPosition::ItemPosition(D2UnitStrc* pItem)
{
    nMode = pItem->mode;
    nPage = ITEMS_GetInvPage(pItem);
    tPoint.X = CLIENTS_GetUnitX(pItem);
    tPoint.Y = CLIENTS_GetUnitY(pItem);
    nBodyLoc = ITEMS_GetBodyLoc(pItem);
}

// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020

inline bool IncrementIfNonZero(RefCount_140236970* pRep)
{
    long nCount;
    do
    {
        nCount = pRep->nUses.load(std::memory_order_relaxed);
        if (nCount == 0)
            return false;
    } while (!pRep->nUses.compare_exchange_weak(nCount, nCount + 1));
    return true;
}

inline void Release(RefCount_140236970* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct InventoryRef
{
    Inventory* pObject;                     // 0x000
    RefCount_140236970* pRep;               // 0x008

    ~InventoryRef()
    {
        if (pRep)
            Release(pRep);
    }
};

// The body of 0x140236970, which the link put in line here.
__forceinline Inventory* UNITS_GetInventory(D2UnitStrc* pUnit)
{
    InventoryRef tRef;
    tRef.pObject = nullptr;
    tRef.pRep = pUnit->pInventoryRep;
    if (tRef.pRep)
    {
        if (IncrementIfNonZero(tRef.pRep))
            tRef.pObject = pUnit->pSharedInventory;
        else
            tRef.pRep = nullptr;
    }
    if (tRef.pObject)
        return tRef.pObject;
    return pUnit->tInventory;
}

inline void ITEMS_SetMovePage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->nMovePage = nPage;
}

inline void ITEMS_SetSocketPosition(D2UnitStrc* pItem, int nPosition)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
        pItemData->nSocketPosition = nPosition;
}

inline D2ClientStrc* UNITS_GetPlayerClient(D2UnitStrc* pPlayer)
{
    return pPlayer->dwUnitType == 0 ? pPlayer->pPlayerData->pClient : nullptr;
}

inline void SCMD_SendPacket42(D2ClientStrc* pClient, const D2GSPacketSrv42& tPacket)
{
    CLIENTS_SendPacket(pClient, &tPacket);
}

inline void SCMD_SendClearCursorTo(D2ClientStrc* pClient, int nUnitType, int nUnitId)
{
    SCMD_SendPacket42(pClient, D2GSPacketSrv42{ 0x42, static_cast<unsigned char>(nUnitType), nUnitId });
}

inline void SCMD_SendClearCursor(D2UnitStrc* pPlayer)
{
    SCMD_SendClearCursorTo(UNITS_GetPlayerClient(pPlayer), pPlayer->dwUnitType, pPlayer->id);
}

inline int INVENTORY_GetCorpseUnitId(D2CorpseStrc* pCorpse)
{
    return pCorpse ? pCorpse->nUnitId : 0;
}

inline D2UnitStrc* UNITS_GetCorpseUnit(D2UnitStrc* pPlayer, int nUnitId)
{
    return SUNIT_GetServerUnit(UNITS_GetGame(pPlayer), 0, nUnitId);
}

inline D2UnitStrc* QUESTS_FindItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2OptionalByteStrc* pDifficulty)
{
    const unsigned char nDifficulty = pDifficulty->bHasValue ? pDifficulty->nValue : pGame->nSlot;
    return ITEMS_FindQuestItemInInventory(UNITS_GetInventory(pUnit), dwCode, nDifficulty);
}

inline void SUNIT_RefreshInventory(D2UnitStrc* pUnit)
{
    sub_0000000140262540(pUnit);
    pUnit->secondaryFlags |= 1;
    // non-original: an empty loop that leaves no code; the flags are read again after it.
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (pUnit->dwUnitType == 0)
        pUnit->secondaryFlags |= 2;
}

// non-original: stands for inlined code whose byte buffer the compiler dropped again; it frees the home slots as the original has them.
__forceinline void DroppedBuffer_14031BC90(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

// Takes every quest item with a code away from a player and the player's corpses.
// After Iblis-Codex QUESTS_DeleteItem and QUESTS_DeleteItemEx (Source/D2Game/Quests/QUESTS.CPP).
// 0x000000014031BC90
void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* p_pPlayer, unsigned int dwCode, D2OptionalByteStrc* pDifficulty)
{
    D2UnitStrc*& pPlayer = p_pPlayer;   // non-original: read through a reference, for the register and home-slot order
    DroppedBuffer_14031BC90(3);
    while (D2UnitStrc* pItem = QUESTS_FindItem(pGame, pPlayer, dwCode, pDifficulty))
    {
        ItemPosition tPosition(pItem);
        int nItemId = pItem->id;
        D2_ASSERT(sub_00000001402D8700(pPlayer, nullptr, &tPosition, nullptr, &nItemId, 0, 1, true));
        switch (tPosition.nMode)
        {
        case 0:
            ITEMS_SetMovePage(pItem, tPosition.nPage);
            sub_0000000140347120(pGame, pPlayer, pItem, 0x20, 4, 0, tPosition.nPage, tPosition.nBodyLoc, tPosition.tPoint);
            ITEMS_SetMovePage(pItem, 0);
            break;
        case 1:
            sub_0000000140347120(pGame, pPlayer, pItem, 0x20, 0x10, 1, tPosition.nPage, tPosition.nBodyLoc, tPosition.tPoint);
            break;
        case 2:
            ITEMS_SetSocketPosition(pItem, tPosition.tPoint.X);
            sub_0000000140347120(pGame, pPlayer, pItem, 0x20, 0x800, 2, tPosition.nPage, tPosition.nBodyLoc, tPosition.tPoint);
            ITEMS_SetSocketPosition(pItem, 0);
            break;
        case 4:
            SCMD_SendClearCursor(pPlayer);
            break;
        }
        sub_00000001402E4020(pGame, pItem);
        SUNIT_RefreshInventory(pPlayer);
    }
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    if (pInventory && pInventory->signature == 0x1020304)
    {
        for (D2CorpseStrc* pCorpse = pInventory->pFirstCorpse; pCorpse; pCorpse = pCorpse->pNext)
        {
            D2UnitStrc* pBody = UNITS_GetCorpseUnit(pPlayer, INVENTORY_GetCorpseUnitId(pCorpse));
            while (D2UnitStrc* pItem = QUESTS_FindItem(pGame, pBody, dwCode, pDifficulty))
            {
                ItemPosition tPosition(pItem);
                int nItemId = pItem->id;
                D2_ASSERT(sub_00000001402D8700(pBody, nullptr, &tPosition, nullptr, &nItemId, 0, 1, true));
                sub_00000001402E4020(pGame, pItem);
                SUNIT_RefreshInventory(pBody);
            }
        }
    }
    pDifficulty->bHasValue = false;
}
