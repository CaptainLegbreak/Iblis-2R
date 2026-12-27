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
    int nAnimMode;                          // 0x00C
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

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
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

struct D2MapAIStrc
{
    int nNodes;                             // 0x000
    char p004[0x4];
    void* pPosition;                        // 0x008
};
struct D2AiControlStrc
{
    char p000[0x78];
    D2MapAIStrc* pMapAI;                    // 0x078
};
struct D2MonsterDataStrc
{
    char p000[0x30];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2Act5Quest1Strc
{
    D2MapAIStrc* pMapAI;                    // 0x000
    char p008[0x10];
    int nLarzukGUID;                        // 0x018
    char p01C[0x1];
    bool bLarzukSpawned;                    // 0x01D
    char p01E[0x1];
    bool bMapAISet;                         // 0x01F
};
struct D2Act5Quest3Strc
{
    char p000[0x91];
    bool bDrehyaSpawned;                    // 0x091
    char p092[0x1];
    bool bNihlathakSpawned;                 // 0x093
    int nDrehyaGUID;                        // 0x094
    char p098[0x4];
    int nNihlathakMonsterInTownGUID;                     // 0x09C
    char p0A0[0x68];
    D2MapAIStrc* pDrehyaMapAI;              // 0x108
    D2MapAIStrc* pNihlathakMapAI;           // 0x110
    bool bDrehyaMapAISet;                   // 0x118
    bool bNihlathakMapAISet;                // 0x119
};

D2MapAIStrc* sub_00000001402A1120(void* pPath);   // 0x00000001402A1120
// iblis: differs the same objects under the type names this unit uses

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline bool QUESTS_ChangeMapAI(D2UnitStrc* pUnit, D2MapAIStrc** ppMapAI)
{
    D2MapAIStrc* pMapAI = *ppMapAI;
    if (!pMapAI || !pMapAI->pPosition)
        return false;
    MONSTERS_GetAiControl(pUnit)->pMapAI = pMapAI;
    return true;
}

inline void ACT5Q1_SetLarzukPath(D2GameStrc* pGame, void* pPath)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 31);
    if (!pQuestData || !pPath)
        return;
    D2Act5Quest1Strc* pQuestDataEx = GetDataEx<D2Act5Quest1Strc>(pQuestData);
    D2MapAIStrc* pMapAI = pQuestDataEx->pMapAI = sub_00000001402A1120(pPath);
    if (!pQuestDataEx->bLarzukSpawned)
        return;
    D2UnitStrc* pUnit = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nLarzukGUID);
    if (pUnit && pMapAI && pMapAI->pPosition && !pQuestDataEx->bMapAISet)
    {
        MONSTERS_GetAiControl(pUnit)->pMapAI = pMapAI;
        pQuestDataEx->pMapAI = nullptr;
        pQuestDataEx->bMapAISet = true;
    }
}

inline void ACT5Q3_SetNihlathakPath(D2GameStrc* pGame, void* pPath)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
    if (!pQuestData || !pPath)
        return;
    D2Act5Quest3Strc* pQuestDataEx = GetDataEx<D2Act5Quest3Strc>(pQuestData);
    D2MapAIStrc* pMapAI = pQuestDataEx->pNihlathakMapAI = sub_00000001402A1120(pPath);
    if (!pQuestDataEx->bNihlathakSpawned)
        return;
    D2UnitStrc* pUnit = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nNihlathakMonsterInTownGUID);
    if (pUnit && pMapAI && pMapAI->pPosition && !pQuestDataEx->bNihlathakMapAISet)
    {
        MONSTERS_GetAiControl(pUnit)->pMapAI = pMapAI;
        pQuestDataEx->pNihlathakMapAI = nullptr;
        pQuestDataEx->bNihlathakMapAISet = true;
    }
}

inline void ACT5Q3_SetDrehyaPath(D2GameStrc* pGame, void* pPath)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 33);
    if (!pQuestData || !pPath)
        return;
    D2Act5Quest3Strc* pQuestDataEx = GetDataEx<D2Act5Quest3Strc>(pQuestData);
    D2MapAIStrc* pMapAI = pQuestDataEx->pDrehyaMapAI = sub_00000001402A1120(pPath);
    if (!pQuestDataEx->bDrehyaSpawned)
        return;
    D2UnitStrc* pUnit = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nDrehyaGUID);
    if (pUnit && pMapAI && pMapAI->pPosition && !pQuestDataEx->bDrehyaMapAISet)
    {
        MONSTERS_GetAiControl(pUnit)->pMapAI = pMapAI;
        pQuestDataEx->pDrehyaMapAI = nullptr;
        pQuestDataEx->bDrehyaMapAISet = true;
    }
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* p) { if (!p) return 0xFFFFFFFF; return p->dwClassId; }
// Hands the walk path of a preset object to the Act 5 quest character that uses it.
// 0x0000000140320DB0
void QUESTS_SetObjectPath(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pPath)
{
    if (!pUnit || pUnit->dwUnitType != 2)
        return;
    switch (UNITS_GetClassId(pUnit))
    {
    case 543:
        ACT5Q1_SetLarzukPath(pGame, pPath);
        break;
    case 461:
        ACT5Q3_SetNihlathakPath(pGame, pPath);
        break;
    case 459:
        ACT5Q3_SetDrehyaPath(pGame, pPath);
        break;
    }
}
