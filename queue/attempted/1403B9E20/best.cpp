#include <iso646.h>
#include "D2Assert.h"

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
};

struct D2StaticPathStrc
{
    char p000[0x10];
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
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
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
    int nAnimMode;                          // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x72];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x18];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x30];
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
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuestId)
            return pQuest;
    }
    return nullptr;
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
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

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

#pragma pack(push, 1)
struct D2GSPacketSrv58
{
    unsigned char nHeader;                  // 0x00
    int nUnitId;                            // 0x01
    unsigned char nAction;                  // 0x05
    unsigned char unk0x06;                  // 0x06
};
#pragma pack(pop)
struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x000
    D2UnitStrc* hObject;                    // 0x008
    D2UnitStrc* hPlayer;                    // 0x010
};
struct Inventory
{
    unsigned int signature;                 // 0x000
    char p004[0x3C];
    D2UnitStrc* pCursorItem;                // 0x040
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x000
    unsigned short Y;                       // 0x002
};
struct ItemPosition
{
    int nMode;                              // 0x000
    int nPage;                              // 0x004
    D2PathPointStrc tPoint;                 // 0x008
    int nBodyLoc;                           // 0x00C

    ItemPosition(int nItemMode)
    {
        nMode = nItemMode;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
};
bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020
void sub_00000001403BA1B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOrifice);   // 0x00000001403BA1B0

inline bool SUNIT_RemoveItem(D2UnitStrc* pUnit, const ItemPosition& tFrom, int& nItemId)
{
    return sub_00000001402D8700(pUnit, nullptr, const_cast<ItemPosition*>(&tFrom), nullptr, &nItemId, 0, 1, false);
}

inline void SUNIT_PlaySound(D2UnitStrc* pUnit, unsigned short nSound, D2UnitStrc* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSound;
    pUnit->pSoundSync = pSoundUnit;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline Inventory* CheckInventory(Inventory* pInventory)
{
    if (!pInventory or pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory;
}

inline D2UnitStrc* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}

inline void D2GAME_SendPacket0x58(D2ClientStrc* pClient, const D2GSPacketSrv58* pPacket)
{
    D2GSPacketSrv58 tPacket = *pPacket;
    CLIENTS_SendPacket(pClient, &tPacket);
}

// Operates the orifice of the last tomb: takes the finished staff from the player's cursor and opens the tomb.
// After Iblis-Codex OBJECTS_OperateFunction25_StaffOrifice (Source/D2Game/Quests/a2q6.cpp).
// 0x00000001403B9E20
int OBJECTS_OperateFunction25_StaffOrifice(D2ObjOperateFnStrc* pOperate, int nOperate)
{
    D2ObjOperateFnStrc* pOp = pOperate;
    if (pOp->hObject && pOp->hObject->nAnimMode != 0)
        return 0;
    if (QUESTRECORD_GetQuestState(sub_00000001402C4E80(pOp->pGame, pOp->hPlayer), 10, 0))
        return 0;
    if (!QUESTS_GetQuestData(pOp->pGame, 13)->bNotIntro)
        return 0;
    D2UnitStrc* pStaff = ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, 0x20747368);
    D2GSPacketSrv58 tPacket = { 0x58, static_cast<int>(UNITS_GetUnitId(pOp->hObject)) };
    if (!pStaff)
    {
        SUNIT_PlaySound(pOp->hPlayer, 20, pOp->hPlayer);
        return 0;
    }
    D2UnitStrc* pCursorItem = INVENTORY_GetCursorItem(sub_0000000140236970(pOp->hPlayer));
    if (pCursorItem)
    {
        if (pCursorItem != pStaff)
        {
            SUNIT_PlaySound(pOp->hPlayer, 20, pOp->hPlayer);
            return 0;
        }
        int nItemId = pCursorItem->id;
        if (!SUNIT_RemoveItem(pOp->hPlayer, ItemPosition(4), nItemId))
        {
            SUNIT_PlaySound(pOp->hPlayer, 20, pOp->hPlayer);
            return 0;
        }
    }
    tPacket.nAction = pCursorItem ? 5 : 0;
    if (!pCursorItem)
    {
        D2GAME_SendPacket0x58(UNITS_GetClient(pOp->hPlayer), &tPacket);
        return 1;
    }
    sub_00000001402E4020(pOp->pGame, pCursorItem);
    sub_00000001403BA1B0(pOp->pGame, pOp->hPlayer, pOp->hObject);
    D2_ASSERT(pOp->hObject && pOp->hObject->nAnimMode != 0);
    D2GAME_SendPacket0x58(UNITS_GetClient(pOp->hPlayer), &tPacket);
    return 1;
}
