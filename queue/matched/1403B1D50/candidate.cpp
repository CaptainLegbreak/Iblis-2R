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
void* GetPlayerData(Unit*); // 0x140236970
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x00000001402E4180

// 0x1403B1D50
int sub_00000001403B1D50(Game* game, Unit* player)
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
