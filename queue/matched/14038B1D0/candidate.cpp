struct Unit;
struct Quest {
    int id;
    unsigned char reserved[254];
    bool found;
    unsigned char padding[525];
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

// 0x14038B1D0
void sub_000000014038B1D0(Game* game, Unit* player)
{
    unsigned char difficulty = game->difficulty;
    void* data = GetPlayerData(player);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, 543515497, difficulty))) {
        Quest* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 33)
            quest = quest->next;
        if (quest)
            quest->found = true;
    }

}
