// Worldstone portal in the Throne of Destruction. Shape from Iblis-Codex's
// OBJECTS_OperateFunction70_BaalPortal (a5q6.cpp), paired by shared callees; D2R checks the
// object's mode first and reads the open flag straight from the quest object.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;
    D2UnitStrc* hObject;
    D2UnitStrc* hPlayer;
};

struct D2QuestDataStrc
{
    unsigned char unk0x00[0xA6];
    unsigned char bWorldStoneChamberOpen;
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void LEVEL_WarpUnit(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nDestinationLevelId, int nTileCalc);   // 0x0000000140488180

// 0x0000000140548C40
int sub_0000000140548C40_OperateBaalPortal(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) == 2)
    {
        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 36);
        if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hPlayer)) == 131 && pQuestData->bWorldStoneChamberOpen)
        {
            LEVEL_WarpUnit(pOp->pGame, pOp->hPlayer, 132, 11);
            return 1;
        }
    }

    return 0;
}
