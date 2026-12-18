// 0x0000000140515870  Source/D2Game/Quests/Quests.cpp
// Based on Iblis-Codex QUESTS_MonsterSpawn (1.14d 0x00545B50, Source/D2Game/Quests/QUESTS.CPP): the council spawn below
// level 108, else 1.14d's sub_0058CFD0, which D2R builds empty, so its call lands on a shared empty body.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

#define LEVEL_FIRST_COUNCIL_LIMIT 108

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void ACT3Q5_SpawnCouncil(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405E98C0
void sub_0000000140078D20_DeleteLock(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140078D20
// iblis: differs 0x140078D20 is an empty body the linker folds; this caller reaches it as 1.14d's (game, unit) quest hook sub_0058CFD0

// 0x0000000140515870
void QUESTS_MonsterSpawn(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) < LEVEL_FIRST_COUNCIL_LIMIT)
    {
        ACT3Q5_SpawnCouncil(pGame, pUnit);
    }
    else
    {
        sub_0000000140078D20_DeleteLock(pGame, pUnit);
    }
}
