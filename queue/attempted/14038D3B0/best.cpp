#include "D2Assert.h"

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
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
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
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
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
    D2QuestDataStrc* pNext;                 // 0x310
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int y;                                  // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};
struct StatList
{
    char p000[0x1C];
    int dwFlags;                            // 0x01C
    char p020[0xB14];
    unsigned int nStates1;                  // 0xB34
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStateCount;                        // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2Act5Quest5Strc
{
    char p000[0x14];
    int nAncientStatueGUID[3];              // 0x014
    int nAncientMonsterGUID[3];             // 0x020
    bool bAncientMonsterSpawned[3];         // 0x02C
    char p02F[0x1];
    int nAncientStatueObjectMode[3];        // 0x030
    bool bAncientStatueRespawned[3];        // 0x03C
    char p03F[0x1];
    int nAncientsSpawned;                   // 0x040
    int nAncientsAlive;                     // 0x044
    bool bAncientsActivated;                // 0x048
    char p049[0x3];
    int nAltarObjectMode;                   // 0x04C
    int nAltarGUID;                         // 0x050
};
void SUNIT_SetUninterruptable(D2UnitStrc* pUnit, int bSet);   // 0x000000014037A2E0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
void sub_00000001403E5120(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x000000014023CB20
void sub_000000014027E980(D2UnitStrc* pUnit);   // 0x000000014027E980
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400
void sub_000000014037BEE0(D2GameStrc* pGame, void* pUnused, unsigned short nQuestEvent, unsigned char nActs);   // 0x000000014037BEE0

struct UnitLists_140377260
{
    char p0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    UnitLists_140377260* pLists = reinterpret_cast<UnitLists_140377260*>(pGame);
    switch (nUnitType)
    {
    case 0:
        return &pLists->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pLists->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pLists->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pLists->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pLists->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppUnit = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppUnit)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppUnit; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline bool STATES_IsUninterruptable(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (GetTables(pUnit->tableIndex)->nStateCount > 54)
            {
                StatList* pStatList = pUnit->stats;
                if (pStatList && pStatList->dwFlags < 0)
                    if (pStatList->nStates1 & 0x400000)
                        return true;
            }
            break;
        }
    }
    return false;
}

inline int RemoveAncientMonster(D2GameStrc* pGame, int nUnitId)
{
    D2UnitStrc* pUnit = SUNIT_GetServerUnit(pGame, 1, nUnitId);
    if (!pUnit)
        return 0;
    if (STATES_IsUninterruptable(pUnit))
        SUNIT_SetUninterruptable(pUnit, 0);
    if (UNITS_GetRoom(pUnit))
    {
        ModeChange tChange;
        sub_00000001403E5120(pUnit, 12, &tChange);
        sub_00000001403E4A40(pGame, &tChange, 1);
        sub_000000014023CB20(UNITS_GetRoom(pUnit), 1, nUnitId);
        sub_000000014027E980(pUnit);
        sub_00000001402AA400(pUnit);
    }
    return 1;
}

// ACT5Q5_DeactivateAncientMonsters (1.14d, body from Iblis-Codex): takes the three ancients off the summit and resets their statues and the altar.
// 0x000000014038D3B0
void sub_000000014038D3B0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData, D2Act5Quest5Strc* pQuestDataEx)
{
    int i;
    for (i = 0; i < 3; ++i)
    {
        if (pQuestDataEx->bAncientMonsterSpawned[i])
        {
            if (RemoveAncientMonster(pGame, pQuestDataEx->nAncientMonsterGUID[i]))
            {
                --pQuestDataEx->nAncientsSpawned;
                --pQuestDataEx->nAncientsAlive;
            }
            else
            {
                // the second argument is never read and the link removed it, so its value here is not known
                sub_000000014037BEE0(pGame, nullptr, i + 540, 4);
            }
            pQuestDataEx->bAncientMonsterSpawned[i] = false;
        }
    }
    pQuestDataEx->bAncientsActivated = false;
    for (i = 0; i < 3; ++i)
    {
        pQuestDataEx->bAncientStatueRespawned[i] = false;
        D2UnitStrc* pStatue = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nAncientStatueGUID[i]);
        if (pStatue)
            UNITS_ChangeAnimMode(pStatue, 0);
        pQuestDataEx->nAncientStatueObjectMode[i] = 0;
    }
    pQuestDataEx->nAltarObjectMode = 0;
    D2UnitStrc* pAltar = SUNIT_GetServerUnit(pGame, 2, pQuestDataEx->nAltarGUID);
    if (pAltar)
        UNITS_ChangeAnimMode(pAltar, 0);
}
