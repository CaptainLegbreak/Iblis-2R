#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
typedef int (*UnitCallback_140378CE0)(D2GameStrc*, D2UnitStrc*, void*);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_000000014036B560(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014036B560
struct Unit;
int STATLIST_GetUnitAlignment(Unit* p);   // 0x0000000140255080
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
struct ModeChange { int mode; D2UnitStrc* unit; D2UnitStrc* target; int x, y; unsigned char direction, event; unsigned short pad22; int velocity; unsigned char distance, pad29; unsigned short pad2A; };
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int);   // 0x00000001403E4A40

struct Monster_140433E40
{
    unsigned int nType;                     // 0x00
    int nClassId;                           // 0x04
    char pad08[4];
    unsigned int nMode;                     // 0x0C
    char pad10[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    char pad128[0x160 - 0x128];
    Monster_140433E40* pRoomNext;           // 0x160
};
struct LevelDef_140433E40 { char pad[0x1F8]; int nLevelId; };
struct Level_140433E40 { char pad[0x90]; LevelDef_140433E40* pDef; };
struct Room_140433E40
{
    char pad00[0x18];
    Level_140433E40* pLevel;                // 0x18
    char pad20[0xA8 - 0x20];
    Monster_140433E40* pUnitFirst;          // 0xA8
    Room_140433E40* pNext;                  // 0xB0
};
struct Act_140433E40 { char pad[0x18]; Room_140433E40* pRoomFirst; };
struct Drlg_140433E40 { char pad[0x18]; Act_140433E40* pAct; };
struct State_140433E40 { char pad[0x2C]; unsigned char nState; };
struct Game
{
    char pad0000[0x190];
    Drlg_140433E40* context;                // 0x190
    char pad0198[0x21D8 - 0x198];
    State_140433E40* quests;                // 0x21D8
};
struct Ex { char gap00[0x13]; unsigned char killed; };

// Once per quest: marks the players and kills every live monster in the Chaos Sanctuary (level 108) except
// Diablo (class 243) and those flagged 0x10000 or that 0x140255080 protects.
// 0x0000000140433E40
void KillMonsters(Game* pGame, Ex* pEx)
{
    if (pEx->killed)
        return;
    pEx->killed = 1;
    pGame->quests->nState = 12;
    SUNIT_IterateUnitsOfType((D2GameStrc*)pGame, 0, nullptr, (UnitCallback_140378CE0)sub_000000014036B560);
    Act_140433E40* pAct = pGame->context->pAct;
    D2_ASSERT(pAct);
    for (Room_140433E40* pRoom = pAct->pRoomFirst; pRoom; pRoom = pRoom->pNext)
    {
        if (pRoom->pLevel->pDef->nLevelId != 108)
            continue;
        Monster_140433E40* pNext;
        for (Monster_140433E40* pUnit = pRoom->pUnitFirst; pUnit; pUnit = pNext)
        {
            pNext = pUnit->pRoomNext;
            if (pUnit->nType == 1 && pUnit->nClassId != 243 && !(pUnit->nFlags & 0x10000)
                && pUnit->nMode != 0 && pUnit->nMode != 12 && !STATLIST_GetUnitAlignment((Unit*)pUnit))
            {
                ModeChange tChange;
                sub_00000001403E5120((D2UnitStrc*)pUnit, 0, (SlotState_1403E5120*)&tChange);
                sub_00000001403E4A40((D2GameStrc*)pGame, &tChange, 1);
            }
        }
    }
}
