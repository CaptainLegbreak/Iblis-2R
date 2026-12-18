struct D2GameStrc;
struct D2UnitStrc;
struct D2RoomStrc;
struct D2QuestDataStrc
{
    unsigned char pad[0x74];
    int nSummitUnits;
};

D2RoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2RoomStrc* pRoom); // 0x00000001402EFC10
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId); // 0x0000000140518220

// 0x000000014054E870
int sub_000000014054E870(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    auto* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom && DUNGEON_GetLevelIdFromRoom(pRoom) == 120 &&
        UNITS_GetUnitMode(pUnit) != 0 && UNITS_GetUnitMode(pUnit) != 17)
    {
        ++QUESTS_GetQuestData(pGame, 35)->nSummitUnits;
    }
    return 0;
}
