#include "D2Assert.h"
template<class T> __forceinline auto Nz_nAnimMode(T* p) -> decltype(p->mode + 0) { if (!p) return (decltype(p->mode + 0))0; return p->mode; }
template<class T> __forceinline auto Nz_dwUnitType(T* p) -> decltype(p->dwUnitType + 0) { if (!p) return (decltype(p->dwUnitType + 0))6; return p->dwUnitType; }
template<class T> __forceinline auto Nz_id(T* p) -> decltype(p->id + 0) { if (!p) return (decltype(p->id + 0))-1; return p->id; }
template<class T> __forceinline auto Nz_dwClassId(T* p) -> decltype(p->dwClassId + 0) { if (!p) return (decltype(p->dwClassId + 0))-1; return p->dwClassId; }

struct D2DataTablesStrc;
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
    int mode;                          // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x98];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x78];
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

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
    D2_ASSERT(pUnit);
    switch (Nz_dwUnitType(pUnit))
    {
    case 2:
    case 4:
    case 5:
        *pCoord = pUnit->pStaticPath->tCoord;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = pUnit->pDynamicPath->wPosX;
            pCoord->nY = pUnit->pDynamicPath->wPosY;
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
// iblis: differs the types this unit names for the same objects
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
// iblis: differs the types this unit names for the same objects

struct D2DataTablesStrc
{
    char p000[0x10EE];
    unsigned short nSuperUniqueIds[3];      // 0x10EE, the entries 43, 44 and 45
};
struct D2Act5Quest5Strc
{
    char p000[0xC];
    int nActivePortalCount;                 // 0x00C
    char p010[0x10];
    int nAncientMonsterGUID[3];             // 0x020
    bool bAncientMonsterSpawned[4];         // 0x02C
    int nAncientStatueObjectMode[3];        // 0x030
    char p03C[0x4];
    int nAncientsSpawned;                   // 0x040
    int nAncientsAlive;                     // 0x044
    bool bAncientsActivated;                // 0x048
};
// iblis: differs the fourth argument is never read and the link removed it
D2UnitStrc* QUESTS_SpawnMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2CoordStrc* pCoord, int nUnused, int nMonsterId);   // 0x0000000140320CD0
void ACT5Q5_DeactivateAncientMonsters(D2GameStrc* pGame, D2QuestDataStrc* pQuestData, D2Act5Quest5Strc* pQuestDataEx);   // 0x0000000140341F90
// iblis: differs the types this unit names for the same objects

// Spawns the Ancient of a statue, or puts all three back while a portal is open.
// Adapted from Iblis-Codex ACT5Q5_SpawnAncientMonsters (Source/D2Game/Quests/a5q5.cpp).
// 0x0000000140342270
void ACT5Q5_SpawnAncientMonsters(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    D2Act5Quest5Strc* pQuestDataEx = GetDataEx<D2Act5Quest5Strc>(pQuestData);
    if ((pUnit && pUnit->mode == 4) || pQuestDataEx->nAncientsSpawned >= 3)
        return;
    int nIndex;
    int nMonsterId;
    switch (UNITS_GetClassId(pUnit))
    {
    case 476:
        nIndex = 2;
        nMonsterId = DATATBLS_GetTables(pQuestData->pGame->nItemsTxtVersion)->nSuperUniqueIds[1];
        break;
    case 475:
        nIndex = 0;
        nMonsterId = DATATBLS_GetTables(pQuestData->pGame->nItemsTxtVersion)->nSuperUniqueIds[0];
        break;
    case 474:
        nIndex = 1;
        nMonsterId = DATATBLS_GetTables(pQuestData->pGame->nItemsTxtVersion)->nSuperUniqueIds[2];
        break;
    default:
        return;
    }
    if (pQuestDataEx->nActivePortalCount > 0)
    {
        ACT5Q5_DeactivateAncientMonsters(pQuestData->pGame, pQuestData, pQuestDataEx);
    }
    else
    {
        D2CoordStrc tCoord;
        UNITS_GetCoords(pUnit, &tCoord);
        // the fourth argument is never read and the link removed it, so its value here is not known
        D2UnitStrc* pAncient = QUESTS_SpawnMonster(pQuestData->pGame, pUnit, &tCoord, 0, nMonsterId);
        if (!pAncient)
        {
            EVENT_ScheduleTimer(pQuestData->pGame, pUnit, 7, pQuestData->pGame->dwGameFrame + 10, nullptr, 0, 0, 0);
            return;
        }
        if (!pUnit || pUnit->mode != 4)
        {
            UNITS_ChangeAnimMode(pUnit, 4);
            pQuestDataEx->nAncientStatueObjectMode[nIndex] = 4;
        }
        pQuestDataEx->bAncientMonsterSpawned[pQuestDataEx->nAncientsSpawned] = true;
        pQuestDataEx->nAncientMonsterGUID[pQuestDataEx->nAncientsSpawned] = UNITS_GetUnitId(pAncient);
        ++pQuestDataEx->nAncientsSpawned;
        ++pQuestDataEx->nAncientsAlive;
        pQuestDataEx->bAncientsActivated = true;
    }
}
