#include "D2Assert.h"

struct D2ItemDataStrc;
struct D2MonsterDataStrc;
struct RefCount_14027D6D0;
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
    void* pTimer;                           // 0x018
    int dwTick;                             // 0x020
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
    char p198[0x10];
    D2SeedStrc pGameSeed;                   // 0x1A8
    char p1B0[0x2028];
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
    RefCount_14027D6D0* pInventoryRep;      // 0x0A0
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
    unsigned char nAct;                     // 0x010
    bool bNotIntro;                         // 0x011
    bool bActive;                           // 0x012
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

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return lSeed;
}

struct D2ClientStrc
{
    int nClientId;                          // 0x000
};

#include <string.h>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Unknown0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct Table;
Table* sub_00000001402CA9C0();   // 0x00000001402CA9C0

inline void* FOG_AllocPool(unsigned long long nSize)
{
    sub_00000001407D0100();
    return reinterpret_cast<IAllocator_415AEB00*>(reinterpret_cast<char*>(&allocator))->Allocate(nSize, 16);
}

struct D2QuestInitTableStrc
{
    void (*pfInit)(D2QuestDataStrc* pQuestData);// 0x000
    unsigned char nAct;                     // 0x008
    char p009[0xB];
    int nChainNo;                           // 0x014
    char p018[0x8];
};
struct D2QuestIntroTableStrc
{
    void (*pfInit)(D2QuestDataStrc* pQuestData);// 0x000
    unsigned char nAct;                     // 0x008
};
extern D2QuestInitTableStrc g_00000001419F0360[37];   // 0x00000001419F0360
extern D2QuestIntroTableStrc g_00000001419F0810[4];   // 0x00000001419F0810

inline void QUESTS_InitQuestData(D2QuestDataStrc* pQuestData, D2GameStrc* pGame, int nChainNo, unsigned char nAct)
{
    memset(pQuestData, 0, sizeof(D2QuestDataStrc));
    pQuestData->id = nChainNo;
    pQuestData->pGame = pGame;
    pQuestData->bActive = false;
    pQuestData->nState = 0;
    pQuestData->bNotIntro = true;
    pQuestData->nAct = nAct;
    pQuestData->players.nGUIDCount = 0;
}

inline void SEED_InitSeed(D2SeedStrc* pSeed)
{
    pSeed->nLowSeed = 1;
    pSeed->nHighSeed = 666;
}

inline void SEED_InitLowSeed(D2SeedStrc* pSeed, unsigned int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}

// After Iblis-Codex QUESTS_QuestInit (0x00545D80, Source/D2Game/Quests/QUESTS.CPP).
// 0x0000000140366020
void QUESTS_QuestInit(D2GameStrc* pGame)
{
    D2QuestDataStrc* pPrev = nullptr;
    for (int i = 0; i < 37; ++i)
    {
        D2QuestDataStrc* pCurrent = new (FOG_AllocPool(sizeof(D2QuestDataStrc))) D2QuestDataStrc();
        QUESTS_InitQuestData(pCurrent, pGame, g_00000001419F0360[i].nChainNo, g_00000001419F0360[i].nAct);
        pCurrent->next = pPrev;
        pPrev = pCurrent;
        if (g_00000001419F0360[i].pfInit)
            g_00000001419F0360[i].pfInit(pCurrent);
    }
    D2QuestDataStrc* pCurrent;
    for (int i = 0; i < 4; ++i)
    {
        pCurrent = new (FOG_AllocPool(sizeof(D2QuestDataStrc))) D2QuestDataStrc();
        pCurrent->id = i + 37;
        pCurrent->pGame = pGame;
        pCurrent->bActive = true;
        pCurrent->nAct = g_00000001419F0810[i].nAct;
        pCurrent->next = pPrev;
        pPrev = pCurrent;
        if (g_00000001419F0810[i].pfInit)
            g_00000001419F0810[i].pfInit(pCurrent);
    }
    D2QuestInfoStrc* pQuestInfo = new (FOG_AllocPool(sizeof(D2QuestInfoStrc))) D2QuestInfoStrc();
    pQuestInfo->bPickedSet = 0;
    pQuestInfo->pLastQuest = pCurrent;
    pQuestInfo->pTimer = nullptr;
    pQuestInfo->dwTick = 0;
    SEED_InitSeed(&pQuestInfo->pSeed);
    SEED_InitLowSeed(&pQuestInfo->pSeed, static_cast<unsigned int>(SEED_RollRandomNumber(&pGame->pGameSeed)));
    pQuestInfo->bExecuting = 0;
    pQuestInfo->pQuestFlags = reinterpret_cast<D2BitBufferStrc*>(sub_00000001402CA9C0());
    pGame->pQuestControl = pQuestInfo;
}
