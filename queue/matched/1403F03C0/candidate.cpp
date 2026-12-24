#include "D2Assert.h"

struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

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
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0xA8];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x80];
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

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x000
    char p008[0x38];
    int nNumRooms;                          // 0x040
    char p044[0x3C];
    int nSubtileX;                          // 0x080
    int nSubtileY;                          // 0x084
    int nSubtileWidth;                      // 0x088
    int nSubtileHeight;                     // 0x08C
    char p090[0x18];
    D2UnitStrc* pUnitFirst;                 // 0x0A8
    D2ActiveRoomStrc* pRoomNext;            // 0x0B0
};
struct D2DrlgStrc
{
    char p000[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x018
};
struct D2DrlgActStrc
{
    char p000[0x10];
    D2DrlgStrc* pDrlg;                      // 0x010
};
struct D2Act3Quest3Strc
{
    char p000[0x2];
    bool bBossHasSpawned;                   // 0x002
    bool bGidbinnObjectActivated;           // 0x003
    bool bBossIsSpawning;                   // 0x004
    bool bSpawnTimerStarted;                // 0x005
    char p006[0x2];
    int nGidbinnX;                          // 0x008
    int nGidbinnY;                          // 0x00C
    char p010[0x8];
    bool bGidbinnObjectInitialized;         // 0x018
    char p019[0xB];
    int nFetishBossGUID;                    // 0x024
};

D2UnitStrc* sub_00000001403DF370(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, void* pCoords, int nMonsterId, int nArg5, int nArg6, int nArg7, int nArg8, short nArg9);   // 0x00000001403DF370
// iblis: differs the same objects under the type names this unit uses
void ACT3Q3_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001403F02A0

inline D2ActiveRoomStrc* DUNGEON_FindRoomBySubtileCoordinates(D2DrlgActStrc* pAct, const D2Act3Quest3Strc* pEx)
{
    if (!pAct->pDrlg)
        return nullptr;
    const int nY = pEx->nGidbinnY; const int nX = pEx->nGidbinnX;
    for (D2ActiveRoomStrc* pRoom = pAct->pDrlg->pRoom; pRoom; pRoom = pRoom->pRoomNext)
    {
        if (nX >= pRoom->nSubtileX && nX < pRoom->nSubtileX + pRoom->nSubtileWidth && nY >= pRoom->nSubtileY && nY < pRoom->nSubtileY + pRoom->nSubtileHeight)
            return pRoom;
    }
    return nullptr;
}

inline bool ACT3Q3_CanSpawnFetishBoss(const D2Act3Quest3Strc* pQuestDataEx)
{
    return pQuestDataEx->bGidbinnObjectInitialized == 1 && pQuestDataEx->bGidbinnObjectActivated && !pQuestDataEx->bBossHasSpawned;
}

inline void ACT3Q3_SpawnFetishBoss(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2Act3Quest3Strc* pQuestDataEx)
{
    pQuestDataEx->bBossIsSpawning = true;
    D2UnitStrc* pMonster = sub_00000001403DF370(pGame, pRoom, nullptr, 407, 1, 0, 0, 0, 0);
    if (pMonster)
    {
        pQuestDataEx->bGidbinnObjectActivated = false;
        pQuestDataEx->bBossHasSpawned = true;
        pQuestDataEx->nFetishBossGUID = pMonster->id;
    }
    pQuestDataEx->bBossIsSpawning = false;
}

// ACT3Q3_SpawnGidbinnBoss (1.14d, body from Iblis-Codex): the timer that brings the Gidbinn's guardian once a player is near the altar.
// 0x00000001403F03C0
bool ACT3Q3_SpawnGidbinnBoss(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    D2Act3Quest3Strc* pQuestDataEx = GetDataEx<D2Act3Quest3Strc>(pQuestData);
    pQuestDataEx->bSpawnTimerStarted = false;
    if (ACT3Q3_CanSpawnFetishBoss(pQuestDataEx))
    {
        D2DrlgActStrc* pAct = pGame->pAct[2];
        D2ActiveRoomStrc* pRoom = DUNGEON_FindRoomBySubtileCoordinates(pAct, pQuestDataEx);
        if (pRoom)
        {
            D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
            const unsigned int nNumRooms = pRoom->nNumRooms;
            for (unsigned int i = 0; i < nNumRooms; ++i)
            {
                D2_ASSERT(ppRoomList[i]);
                for (D2UnitStrc* pUnit = ppRoomList[i]->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
                {
                    if (pUnit->dwUnitType == 0)
                    {
                        ACT3Q3_SpawnFetishBoss(pGame, pRoom, pQuestDataEx);
                        pQuestData->pfCallback[8] = ACT3Q3_Callback08_MonsterKilled;
                        return true;
                    }
                }
            }
        }
    }
    return true;
}
