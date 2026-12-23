struct Unit;
struct Quest {
    int id;
    unsigned char reserved[32];
    bool found;
    unsigned char padding[747];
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

// 0x1404385F0
void sub_00000001404385F0(Game* game, Unit* player)
{
    unsigned char difficulty = game->difficulty;
    void* data = GetPlayerData(player);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)data, 543318626, difficulty))) {
        Quest* quest;
        if (game->quests) {
            for (quest = game->quests->first; quest; quest = quest->next) {
                if (quest->id == 15)
                    goto found;
            }
        }
        quest = nullptr;
        found:
        quest->found = true;
    }

}
