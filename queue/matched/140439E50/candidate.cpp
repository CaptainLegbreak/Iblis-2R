struct Game {
    unsigned char reserved[12];
    int mode;
};
struct Quest {
    void* callbacks;
    Game* game;
};
void UpdateQuest(Quest*); // 0x140411E50

// 0x140439E50
int sub_0000000140439E50(Quest* quest)
{
    if (quest->game && quest->game->mode == 2) {
        UpdateQuest(quest);
        return 1;
    }
    return 0;
}
