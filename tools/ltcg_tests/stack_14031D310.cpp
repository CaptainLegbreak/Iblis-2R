#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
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
    unsigned char nDifficulty;              // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
    int dwInteractId;                       // 0x0F8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0xDD];
    unsigned char tableIndex;               // 0x1BD
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    D2TextHeaderStrc* pTextControl;         // 0x028
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2Act2Quest4Strc
{
    char p000[0x10];
    bool bJerhynStartInitialized;           // 0x010
    bool bJerhynPalaceInitialized;          // 0x011
    char p012[0x1];
    bool bJerhynTeleportedToPalace;         // 0x013
    char p014[0x1];
    bool bHaremBlockerInitialized;          // 0x015
    bool abJerhynHaremWalk[2];              // 0x016
    bool bJerhynInPalace;                   // 0x018
    bool bJerhynCoordinatesStored;          // 0x019
    char p01A[0x2];
    bool bGuardAtPost;                      // 0x01C
    bool bGuardSteppedAside;                // 0x01D
    bool bPlayerCloseToHaremBlocker;        // 0x01E
    char p01F[0x1];
    int nPlayerCloseToHaremBlockerGUID;     // 0x020
    D2CoordStrc tHaremBlockerCoords;        // 0x024
    D2CoordStrc tJerhynCoords;              // 0x02C
    char p034[0x8];
    int nHaremBlockerGUID;                  // 0x03C
    int nJerhynGUID;                        // 0x040
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x2];
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

int sub_0000000140281330(D2BitBufferStrc* pQuestFlags, int nQuest, int nState);   // 0x0000000140281330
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
    union { D2CoordStrc tCoord; struct { int nX; int nY; }; };// 0x010
};
struct SpawnArgs_1403E4640
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};
void* D2GAME_SpawnNormalMonster(SpawnArgs_1403E4640* pArgs);   // 0x00000001403E3D80
void sub_000000014031FB80(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom, int nArg7, int nArg8);   // 0x000000014031FB80
// iblis: differs its last two arguments are never read, but every caller keeps their slots in its frame
struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2ActiveRoomStrc* pRoom;                // 0x010
    char p018[0x10];
    int nX;                                 // 0x028
    int nY;                                 // 0x02C
};

inline D2Act2Quest4Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act2Quest4Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    if (!pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
    }
    return nullptr;
}

inline int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    return sub_0000000140281330(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline void QUESTS_GetFreePosition(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, int nSize, int nMask, D2ActiveRoomStrc** ppFreeRoom)
{
    // the first and the last two arguments are never read and the link removed them, so their values here are not known
    sub_000000014031FB80(nullptr, pRoom, pCoord, nSize, nMask, ppFreeRoom, 0, 0);
}

inline D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned int nUnitId, unsigned short nFlags)
{
    SpawnArgs_1403E4640 t;
    t.p38 = nullptr;
    t.n20 = nUnitId;
    t.n18 = nClassId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;
    return static_cast<D2UnitStrc*>(D2GAME_SpawnNormalMonster(&t));
}

inline void ACT2Q4_InitializeJerhynStartObject(D2QuestDataStrc* pQuestData, D2ObjInitFnStrc* pOp)
{
    D2Act2Quest4Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (pQuestDataEx->bJerhynPalaceInitialized || QUESTS_GetGlobalState(pQuestData->pGame, 8, 13) || QUESTS_GetGlobalState(pQuestData->pGame, 12, 13))
        return;
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, 13);
    if (!pQuest || !pQuest->bNotIntro || pQuest->fState >= 2)
        return;
    D2ActiveRoomStrc* pRoom = pOp->pRoom;
    D2CoordStrc tCoord;
    tCoord.nX = pOp->nX;
    tCoord.nY = pOp->nY;
    QUESTS_GetFreePosition(pRoom, &tCoord, 2, 0x100, &pRoom);
    D2UnitStrc* pJerhyn = SpawnMonster(pQuestData->pGame, pRoom, tCoord.nX, tCoord.nY, 201, 1, -1, 0, 0);
    if (pJerhyn)
    {
        pQuestDataEx->bJerhynStartInitialized = true;
        pQuestDataEx->nJerhynGUID = pJerhyn->id;
    }
}

// OBJECTS_InitFunction for Jerhyn's start place (1.14d, body from Iblis-Codex).
// 0x000000014031D310
void sub_000000014031D310(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 11);
    if (pQuestData)
        ACT2Q4_InitializeJerhynStartObject(pQuestData, pOp);
}
