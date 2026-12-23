struct Unit;
struct Quest {
    int id;
    unsigned char reserved[40];
    int count;
    unsigned char padding[736];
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

// 0x14043A0D0
int sub_000000014043A0D0(Game* game, Unit* player)
{
    unsigned char difficulty = game->difficulty;
    void* data = GetPlayerData(player);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, 544826737, difficulty)))
        return 0;
    difficulty = game->difficulty;
    data = GetPlayerData(player);
    if (!((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, 540173937, difficulty))) {
        Quest* quest = game->quests ? game->quests->first : nullptr;
        while (quest && quest->id != 16)
            quest = quest->next;
        if (quest)
            ++quest->count;
    }
    return 0;
}
