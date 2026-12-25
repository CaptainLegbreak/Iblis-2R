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
    D2GameStrc* pUnkD8;                      // 0x0D8
};
struct D2MissilesTxt
{
    char aPad00[0xBC];
    unsigned int nRangeCalc;                // 0xBC
    char aPadC0[0x10C];
};
struct D2DataTablesStrc
{
    char aPad0000[0x1120];
    D2MissilesTxt* pMissilesTxt;            // 0x1120
    unsigned long long nMissilesTxtRecordCount;   // 0x1128
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnk8;                            // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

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
    int id;                           // 0x000
    char aPad004[0x1F];
    bool timerStarted;                      // 0x023
    char aPad024[9];
    bool b2D;                // 0x02D
    bool bStaffItemsRemoved;                // 0x02E
    char aPad02F[0x2E1];
    D2QuestDataStrc* next;                 // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    char aPad08[0x24];
    unsigned char n2C;                      // 0x2C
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
struct Unit_1402C4E80;
struct Owner_1402C4E80;
struct Unit;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, void* pArg);
typedef bool (*QUESTUPDATE)(D2GameStrc* pUnkD8, D2QuestDataStrc* pQuest);

void QUESTS_DeleteItemEx(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x000000014031BC90
// iblis: differs the verified tree names the game struct both Game and D2GameStrc; this unit uses D2GameStrc
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
unsigned short sub_00000001403330E0(void* context, D2UnitStrc* player);   // 0x00000001403330E0
void IterateParty(D2GameStrc* pUnkD8, unsigned short nId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x0000000140332B40
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pUnkD8, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
int MISSILE_EvaluateMissileFormula(unsigned char version, D2UnitStrc* missile, D2UnitStrc* owner, unsigned calc, int id, int level);   // 0x000000014028D750
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QUESTUPDATE pfnCallback, int nTicks);   // 0x000000014031B570
void UNITS_ChangeAnimMode(Unit* pUnit, int nMode);   // 0x0000000140238380
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* p, int x, int y);   // 0x0000000140255D60
void sub_00000001403B9C90(D2GameStrc* arg1, D2UnitStrc* arg2, void* arg3);   // 0x00000001403B9C90
int sub_0000000140320170(D2GameStrc* arg1, D2UnitStrc* arg2);   // 0x0000000140320170
bool ACT2Q6_Timer_OpenTomb(D2GameStrc* pUnkD8, D2QuestDataStrc* pQuest);   // 0x00000001403B9770

__forceinline unsigned char* QUESTS_GetFlags(D2GameStrc* pUnkD8, D2UnitStrc* pUnit)
{
    unsigned char** const ppFlags = static_cast<unsigned char**>(sub_00000001402C4E80(reinterpret_cast<Owner_1402C4E80*>(pUnkD8), reinterpret_cast<Unit_1402C4E80*>(pUnit)));
    D2_ASSERT(ppFlags);
    return *ppFlags;
}
__forceinline void QUESTRECORD_SetQuestState(unsigned char* pFlags, int nQuest, int nState)
{
    pFlags[2 * nQuest + (nState >> 3)] |= 1 << (nState & 7);
}
__forceinline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}
__forceinline void QUESTS_TriggerFX(D2GameStrc* pUnkD8, unsigned char n2C)
{
    pUnkD8->pQuestControl->n2C = n2C;
    SUNIT_IterateUnitsOfType(pUnkD8, 0, nullptr, reinterpret_cast<UnitCallback_14032D5F0>(sub_0000000140320170));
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
__forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pUnkD8, int nQuest)
{
    if (pUnkD8->pQuestControl)
    {
        for (D2QuestDataStrc* pQuest = pUnkD8->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuest)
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
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x00000001403BA1B0
void sub_00000001403BA1B0(D2GameStrc* pUnkD8, D2UnitStrc* pUnit, D2UnitStrc* pObject)
{
    ScopeObject tScope;   // non-original: no code, see ScopeObject
{ D2QuestEventStrc t; QUESTS_DeleteItemEx(pUnkD8, pUnit, ' 1rt', &t); } { D2QuestEventStrc t; QUESTS_DeleteItemEx(pUnkD8, pUnit, ' tsh', &t); } { D2QuestEventStrc t; QUESTS_DeleteItemEx(pUnkD8, pUnit, ' piv', &t); } { D2QuestEventStrc t; QUESTS_DeleteItemEx(pUnkD8, pUnit, ' fsm', &t); }
    QUESTRECORD_SetQuestState(QUESTS_GetFlags(pUnkD8, pUnit), 10, 0);
    QUESTRECORD_SetQuestState(QUESTS_GetFlags(pUnkD8, pUnit), 10, 13);
    const unsigned short nPartyId = SUNIT_GetPartyId(pUnit);
    if (nPartyId != 0xFFFF)
        IterateParty(pUnkD8, nPartyId, reinterpret_cast<int (*)(D2GameStrc *,D2UnitStrc *)>(sub_00000001403B9C90), nullptr);

    QUESTS_TriggerFX(pUnkD8, 3);
    D2MissilesTxt* const pMissile = DATATBLS_GetMissilesTxtRecord(pUnkD8->nVersion, 338);
    const int nTicks = (MISSILE_EvaluateMissileFormula(pUnkD8->nVersion, nullptr, nullptr, pMissile->nRangeCalc, 338, 1) - 75) / 20;
    D2QuestDataStrc* const pQuest = QUESTS_GetQuestData(pUnkD8, 13);
    pQuest->b2D = true;
    pQuest->bStaffItemsRemoved = true;
    if (!pQuest->timerStarted)
    {
        QUESTS_CreateTimer(pQuest, ACT2Q6_Timer_OpenTomb, nTicks);
        pQuest->timerStarted = true;
    }

    UNITS_ChangeAnimMode(reinterpret_cast<Unit*>(pObject), 1);
    D2ActiveRoomStrc* const pObjectRoom = UNITS_GetRoom(pObject);
    D2_ASSERT(pObjectRoom);
    const int nY = UNITS_GetClientY(pObject) + 3;
    D2ActiveRoomStrc* const pRoom = COLLISION_GetRoomBySubTileCoordinates(pObjectRoom, UNITS_GetClientX(pObject) - 13, nY);
    DUNGEON_ToggleHasPortalFlag(pObjectRoom);
    if (pRoom)
        DUNGEON_ToggleHasPortalFlag(pRoom);
}
