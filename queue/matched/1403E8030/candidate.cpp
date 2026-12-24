#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_14032D5F0)(D2GameStrc*, D2UnitStrc*, void*);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
int sub_0000000140320170(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140320170
struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x000000014020F240
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
struct ModeChange { int mode; D2UnitStrc* unit; D2UnitStrc* target; int x, y; unsigned char direction, event; unsigned short pad22; int velocity; unsigned char distance, pad29; unsigned short pad2A; };
void sub_000000014038C4A0(D2GameStrc*, ModeChange*, int);   // 0x000000014038C4A0

struct Monster_1403E8030
{
    unsigned int nType;                     // 0x00
    int nClassId;                           // 0x04
    char pad08[4];
    unsigned int nMode;                     // 0x0C
    char pad10[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    char pad128[0x160 - 0x128];
    Monster_1403E8030* pRoomNext;           // 0x160
};
struct LevelDef_1403E8030 { char pad[0x1F8]; int nLevelId; };
struct Level_1403E8030 { char pad[0x90]; LevelDef_1403E8030* pDef; };
struct Room_1403E8030
{
    char pad00[0x18];
    Level_1403E8030* pLevel;                // 0x18
    char pad20[0xA8 - 0x20];
    Monster_1403E8030* pUnitFirst;          // 0xA8
    Room_1403E8030* pNext;                  // 0xB0
};
struct Act_1403E8030 { char pad[0x18]; Room_1403E8030* pRoomFirst; };
struct Drlg_1403E8030 { char pad[0x18]; Act_1403E8030* pAct; };
struct State_1403E8030 { char pad[0x2C]; unsigned char nState; };
struct Game
{
    char pad0000[0x190];
    Drlg_1403E8030* context;                // 0x190
    char pad0198[0x21D8 - 0x198];
    State_1403E8030* quests;                // 0x21D8
};
struct Ex { char gap00[0x13]; unsigned char killed; };

// Once per quest: marks the players and kills every live monster in the Chaos Sanctuary (level 108) except
// Diablo (class 243) and those flagged 0x10000 or that 0x14020F240 protects.
// 0x00000001403E8030
void KillMonsters(Game* pGame, Ex* pEx)
{
    if (pEx->killed)
        return;
    pEx->killed = 1;
    pGame->quests->nState = 12;
    SUNIT_IterateUnitsOfType((D2GameStrc*)pGame, 0, nullptr, (UnitCallback_14032D5F0)sub_0000000140320170);
    Act_1403E8030* pAct = pGame->context->pAct;
    D2_ASSERT(pAct);
    for (Room_1403E8030* pRoom = pAct->pRoomFirst; pRoom; pRoom = pRoom->pNext)
    {
        if (pRoom->pLevel->pDef->nLevelId != 108)
            continue;
        Monster_1403E8030* pNext;
        for (Monster_1403E8030* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pNext)
        {
            pNext = pUnit->pRoomNext;
            if (pUnit->nType == 1 && pUnit->nClassId != 243 && !(pUnit->nFlags & 0x10000)
                && pUnit->nMode != 0 && pUnit->nMode != 12 && !STATLIST_GetUnitAlignment((Unit*)pUnit))
            {
                ModeChange tChange;
                sub_000000014038CB80((D2UnitStrc*)pUnit, 0, (SlotState_14038CB80*)&tChange);
                sub_000000014038C4A0((D2GameStrc*)pGame, &tChange, 1);
            }
        }
    }
}
