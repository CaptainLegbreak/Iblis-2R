struct Unit;
struct Quest {
    int id;
    unsigned char reserved[188];
    bool found;
    unsigned char padding[591];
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

// 0x140423430
void sub_0000000140423430(Game* game, Unit* player)
{
    unsigned char difficulty = game->difficulty;
    void* data = GetPlayerData(player);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, 544040040, difficulty))) {
        Quest* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 3)
            quest = quest->next;
        if (quest)
            quest->found = true;
    }

}
