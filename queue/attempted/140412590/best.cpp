// Iblis-Codex: ACT2Q6_DeleteAllHoradricItemsAndOpenTomb (Source/D2Game/Quests/a2q6.cpp).
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct Path
{
    unsigned short nOffsetX;                // 0x00
    unsigned short x;                       // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short y;                       // 0x06
    char aPad08[8];
    int staticX;                            // 0x10
    int staticY;                            // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aPad004[0x34];
    Path* pPath;                            // 0x038
    char aPad040[0x98];
    D2GameStrc* pGame;                      // 0x0D8
};
struct D2MissilesTxt
{
    char aPad00[0xBC];
    unsigned int nRangeCalc;                // 0xBC
    char aPadC0[0x10C];
};
struct D2DataTablesStrc
{
    char aPad0000[0x1158];
    D2MissilesTxt* pMissilesTxt;            // 0x1158
    unsigned long long nMissilesTxtRecordCount;   // 0x1160
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnk8;                            // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct D2DrlgRoomStrc
{
    char aPad00[0x50];
    unsigned int dwFlags;                   // 0x50
};
struct D2ActiveRoomStrc
{
    char aPad00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2QuestDataStrc
{
    int nQuestNo;                           // 0x000
    char aPad004[0x1F];
    bool bTimerActive;                      // 0x023
    char aPad024[9];
    bool bObjectsNeedUpdate;                // 0x02D
    bool bStaffItemsRemoved;                // 0x02E
    char aPad02F[0x2E1];
    D2QuestDataStrc* pPrev;                 // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    char aPad08[0x24];
    unsigned char nFX;                      // 0x2C
};
struct D2GameStrc
{
    char aPad0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char aPad0107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2QuestEventStrc
{
    unsigned char unk0x00;                  // 0x00
    unsigned char unk0x01;                  // 0x01

    D2QuestEventStrc() : unk0x01(0) {}
};
struct Unit_14030DF30;
struct Owner_14030DF30;
struct Unit;
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
typedef bool (*QUESTUPDATE)(D2GameStrc* pGame, D2QuestDataStrc* pQuest);

void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x0000000140366FF0
// iblis: differs the verified tree names the game struct both Game and D2GameStrc; this unit uses D2GameStrc
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
unsigned short sub_000000014037E960(void* context, D2UnitStrc* player);   // 0x000000014037E960
void sub_000000014037E200(D2GameStrc* pGame, unsigned short nId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x000000014037E200
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_00000001402C1B20(unsigned char version, D2UnitStrc* missile, D2UnitStrc* owner, unsigned calc, int id, int level);   // 0x00000001402C1B20
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QUESTUPDATE pfnCallback, int nTicks);   // 0x00000001403669E0
void sub_000000014027F320(Unit* pUnit, int nMode);   // 0x000000014027F320
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* p, int x, int y);   // 0x000000014029DA80
int sub_0000000140412070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140412070
int sub_000000014036B560(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014036B560
bool sub_0000000140411B50(D2GameStrc* pGame, D2QuestDataStrc* pQuest);   // 0x0000000140411B50

__forceinline unsigned char* QUESTS_GetFlags(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    unsigned char** const ppFlags = static_cast<unsigned char**>(sub_000000014030DF30(reinterpret_cast<Owner_14030DF30*>(pGame), reinterpret_cast<Unit_14030DF30*>(pUnit)));
    D2_ASSERT(ppFlags);
    return *ppFlags;
}
__forceinline void QUESTRECORD_SetQuestState(unsigned char* pFlags, int nQuest, int nState)
{
    pFlags[2 * nQuest + (nState >> 3)] |= 1 << (nState & 7);
}
__forceinline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pGame && pUnit->dwUnitType == 0)
        return sub_000000014037E960(pUnit->pGame, pUnit);
    return 0xFFFF;
}
__forceinline void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX)
{
    pGame->pQuestControl->nFX = nFX;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_000000014036B560);
}
__forceinline D2DataTablesStrc* GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nVersion, unsigned long long nId)
{
    D2DataTablesStrc* const pTables = GetDataTables(nVersion);
    if (nId >= pTables->nMissilesTxtRecordCount)
        return nullptr;
    return &pTables->pMissilesTxt[nId];
}
__forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (pGame->pQuestControl)
    {
        for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->pPrev)
        {
            if (pQuest->nQuestNo == nQuest)
                return pQuest;
        }
    }
    return nullptr;
}
__forceinline int UNITS_GetClientX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticX;
    default:
        return pUnit->pPath ? pUnit->pPath->x : 0;
    }
}
__forceinline int UNITS_GetClientY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->y;
        return 0;
    }
}
__forceinline void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom)
{
    pRoom->data->dwFlags |= 0x400000;
}

// Takes the Horadric staff and its parts from a player and his party, and opens the tomb behind the orifice.
// 0x0000000140412590
void sub_0000000140412590(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pObject)
{
    D2QuestEventStrc tEvent;
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pUnit, ' 1rt', &tEvent);
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pUnit, ' tsh', &tEvent);
    sub_0000000140366FF0(pGame, pUnit, ' piv', &tEvent);
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pUnit, ' fsm', &tEvent);
    QUESTRECORD_SetQuestState(QUESTS_GetFlags(pGame, pUnit), 10, 0);
    QUESTRECORD_SetQuestState(QUESTS_GetFlags(pGame, pUnit), 10, 13);
    const unsigned short nPartyId = SUNIT_GetPartyId(pUnit);
    if (nPartyId != 0xFFFF)
        sub_000000014037E200(pGame, nPartyId, sub_0000000140412070, nullptr);

    QUESTS_TriggerFX(pGame, 3);
    D2MissilesTxt* const pMissile = DATATBLS_GetMissilesTxtRecord(pGame->nVersion, 338);
    const int nTicks = (sub_00000001402C1B20(pGame->nVersion, nullptr, nullptr, pMissile->nRangeCalc, 338, 1) - 75) / 20;
    D2QuestDataStrc* const pQuest = QUESTS_GetQuestData(pGame, 13);
    pQuest->bObjectsNeedUpdate = true;
    pQuest->bStaffItemsRemoved = true;
    if (!pQuest->bTimerActive)
    {
        QUESTS_CreateTimer(pQuest, sub_0000000140411B50, nTicks);
        pQuest->bTimerActive = true;
    }

    sub_000000014027F320(reinterpret_cast<Unit*>(pObject), 1);
    D2ActiveRoomStrc* const pObjectRoom = UNITS_GetRoom(pObject);
    D2_ASSERT(pObjectRoom);
    const int nY = UNITS_GetClientY(pObject) + 3;
    D2ActiveRoomStrc* const pRoom = sub_000000014029DA80(pObjectRoom, UNITS_GetClientX(pObject) - 13, nY);
    DUNGEON_ToggleHasPortalFlag(pObjectRoom);
    if (pRoom)
        DUNGEON_ToggleHasPortalFlag(pRoom);
}
