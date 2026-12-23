#include "D2Assert.h"

struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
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
    int mode;                               // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x80];
    D2UnitStrc* pRoomNext;                  // 0x160
    char p168[0x55];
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
struct D2Act5Quest2Strc
{
    char p000[0x84];
    bool bQualKehkActivated;                // 0x084
    char p085[0x23];
    int nKilledWussies;                     // 0x0A8
    int nFreedWussies;                      // 0x0AC
    int nWussieGUIDs[3][5];                 // 0x0B0
    char p0EC[0x1C];
    bool bGroupDone[3];                     // 0x108
    char p10B[0x9];
    int nGroupKills[3];                     // 0x114
    int nFreedWussieGUIDs[15];              // 0x120
    int nWussiesInRangeToDoor;              // 0x15C
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;               // 0x013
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
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x0000000140378CE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2DrlgLevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p000[0x50];
    unsigned int dwFlags;                   // 0x050
    char p054[0x3C];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x000
    char p008[0x10];
    D2DrlgRoomStrc* data;              // 0x018
    char p020[0x20];
    int nNumRooms;                          // 0x040
    char p044[0x64];
    D2UnitStrc* pUnitFirst;                 // 0x0A8
};
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
void sub_0000000140387DE0(D2QuestDataStrc* pQuestData, D2UnitStrc* pTarget);   // 0x0000000140387DE0
// iblis: differs the same objects under the type names this unit uses
int sub_0000000140387520(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x0000000140387520
int sub_0000000140387D70(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x0000000140387D70

inline D2Act5Quest2Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act5Quest2Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset)
{
    if (!pRoom)
        return;
    if (bReset)
        pRoom->data->dwFlags &= ~0x400000;
    else
        pRoom->data->dwFlags |= 0x400000;
}


__forceinline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline int GetWussieGroupIndex(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    D2Act5Quest2Strc* pQuestDataEx = GetDataEx(pQuestData);
    const int nUnitId = UNITS_GetUnitId(pUnit);
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 5; ++j)
        {
            if (nUnitId == pQuestDataEx->nWussieGUIDs[i][j])
                return i;
        }
    }
    return -1;
}

// ACT5Q2_Callback08_MonsterKilled (1.14d, body from Iblis-Codex): counts the freed and the killed barbarians.
// 0x0000000140387E50
void sub_0000000140387E50(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest2Strc* pQuestDataEx = GetDataEx(pQuestData);
    if (!pQuestData->bNotIntro)
        return;
    D2UnitStrc* pTarget = pQuestArg->pTarget;
    if (pTarget && pTarget->dwClassId == 434)
    {
        DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pTarget), 0);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pTarget);
        if (pRoom)
        {
            D2ActiveRoomStrc** ppRooms = pRoom->ppRoomList;
            const unsigned int nRooms = pRoom->nNumRooms;
            for (unsigned int i = 0; i < nRooms; ++i)
            {
                D2_ASSERT(ppRooms[i]);
                for (D2UnitStrc* pUnit = ppRooms[i]->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
                {
                    if (pUnit->dwUnitType == 1 && pUnit->dwClassId == 534 && pUnit->mode != 12 && pUnit->mode != 0 && UNITS_GetDistanceToOtherUnit(pUnit, pQuestArg->pTarget) < 15)
                    {
                        pQuestDataEx->nFreedWussieGUIDs[pQuestDataEx->nWussiesInRangeToDoor] = UNITS_GetUnitId(pUnit);
                        ++pQuestDataEx->nWussiesInRangeToDoor;
                        ++pQuestDataEx->nFreedWussies;
                    }
                }
            }
        }
    }
    else
    {
        for (int i = 0; i < pQuestDataEx->nWussiesInRangeToDoor; ++i)
        {
            if (UNITS_GetUnitId(pTarget) == pQuestDataEx->nFreedWussieGUIDs[i])
            {
                sub_0000000140387DE0(pQuestData, pTarget);
                return;
            }
        }
        ++pQuestDataEx->nKilledWussies;
    }
    if (pQuestDataEx->nKilledWussies >= 5 && pQuestData->nState != 12)
    {
        pQuestData->nStatusFlags = 0;
        pQuestData->nState = 12;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback>(sub_0000000140387520));
        pQuestDataEx->bQualKehkActivated = false;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pQuestArg->pPlayer, reinterpret_cast<UnitCallback>(sub_0000000140387D70));
    }
    const int nGroup = GetWussieGroupIndex(pQuestData, pQuestArg->pTarget);
    if (nGroup >= 0)
    {
        ++pQuestDataEx->nGroupKills[nGroup];
        if (pQuestDataEx->nGroupKills[nGroup] >= 5)
            pQuestDataEx->bGroupDone[nGroup] = true;
    }
}
