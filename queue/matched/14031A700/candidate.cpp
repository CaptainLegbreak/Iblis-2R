#include "D2Assert.h"

struct D2ItemDataStrc;
struct D2MonsterDataStrc;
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
        D2MonsterDataStrc* pMonsterData;    // 0x010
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
    Inventory* pInventory;                  // 0x090
    Inventory* pSharedInventory;            // 0x098
    RefCount_140236970* pInventoryRep;      // 0x0A0
    char p0A8[0xA];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[0x4];
    D2UnitStrc* pSoundSync;                 // 0x0B8
    char p0C0[0x18];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x38];
    unsigned int dwDropItemCode;            // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int dwFlags128;                // 0x128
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

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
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

struct D2ObjectsTxt
{
    char p000[0x15E];
    unsigned char nOperateFn;               // 0x15E
};
struct D2Act5Quest3Strc
{
    char p000[0xA4];
    bool bFrozenAnyaObjectSpawned;          // 0x0A4
};
struct D2Act5Quest5Strc
{
    bool bAncientsDefeated;                // 0x000
    char p001[0x43];
    int nAncientsAlive;                     // 0x044
    char p048[0x4];
    int nAltarObjectMode;                   // 0x04C
};

D2ObjectsTxt* sub_0000000140254330(unsigned char nVersion, unsigned int nId);   // 0x0000000140254330
// iblis: differs the same object, seen through the types this unit names

inline unsigned int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

// Tells whether a quest object may answer a player with the text of the given string.
// 0x000000014031A700
bool sub_000000014031A700(D2GameStrc* pGame, D2UnitStrc* pObject, D2UnitStrc* pPlayer, int nStringId)
{
    D2ObjectsTxt* pRecord = sub_0000000140254330(pGame->nItemsTxtVersion, UNITS_GetClassId(pObject));
    switch (nStringId)
    {
    case 127:
    {
        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 5);
        if (pRecord->nOperateFn == 6 && UNITS_GetAnimMode(pObject) > 0 && pQuestData && pQuestData->bNotIntro)
            return true;
        break;
    }
    case 396:
        if (pRecord->nOperateFn == 42 && UNITS_GetAnimMode(pObject) > 0)
            return true;
        break;
    case 20002:
    {
        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
        if (!pQuestData || (pQuestData->bNotIntro && pQuestData->fState >= 4))
            return false;
        if (pRecord->nOperateFn == 65 && UNITS_GetAnimMode(pObject) > 0 && GetDataEx<D2Act5Quest5Strc>(pQuestData)->nAltarObjectMode == 2)
            return true;
        break;
    }
    case 20131:
    {
        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
        if (pQuestData && pRecord->nOperateFn == 67 && pQuestData->bNotIntro && GetDataEx<D2Act5Quest3Strc>(pQuestData)->bFrozenAnyaObjectSpawned)
        {
            if (!ITEMS_FindQuestItem(pGame, pPlayer, 0x20656369))
                return true;
        }
        break;
    }
    case 20169:
    {
        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
        if (pQuestData && !GetDataEx<D2Act5Quest5Strc>(pQuestData)->nAncientsAlive && GetDataEx<D2Act5Quest5Strc>(pQuestData)->bAncientsDefeated && pQuestData->bNotIntro && pRecord->nOperateFn == 69)
        {
            if (QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pPlayer), 39, 0) != 0 && QUESTRECORD_GetQuestState(sub_00000001402C4E80(pGame, pPlayer), 39, 4) == 0)
                return true;
        }
        break;
    }
    }
    return false;
}
