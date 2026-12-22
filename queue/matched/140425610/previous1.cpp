struct Quest {
    unsigned char reserved[20];
    unsigned char state;
    unsigned char padding[90];
    unsigned char completed;
};
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0
void UpdateQuest(Quest*); // 0x140424DE0

// 0x140425610
void sub_0000000140425610(Quest* quest)
{
    if (quest->completed != 1 && quest->state <= 5) {
        QUESTS_StateDebug(quest, 3);
        UpdateQuest(quest);
    }
}
