struct Unit;
struct Quest {
    int id;
    unsigned char reserved[48];
    int count;
    unsigned char padding[728];
    Quest* next;
};
struct QuestList {
    Quest* first;
};
struct Game {
    unsigned char reserved[260];
    unsigned char difficulty;
    unsigned char padding[8403];
    QuestList* quests;
};
void* GetPlayerData(Unit*); // 0x14027D6D0
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

// 0x14040A580
int sub_000000014040A580(Game* game, Unit* player)
{
    unsigned char difficulty = game->difficulty;
    void* data = GetPlayerData(player);
    if (!((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, 544763746, difficulty))) {
        Quest* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 9)
            quest = quest->next;
        if (quest)
            ++quest->count;
    }
    return 0;
}
