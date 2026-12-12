struct Quest {
    unsigned char reserved[17];
    unsigned char active;
    unsigned char padding[2];
    unsigned char state;
};
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0

// 0x1404329D0
bool sub_00000001404329D0(Quest* quest)
{
    if (quest->state == 0 && quest->active == 1)
        QUESTS_StateDebug(quest, 1);
    return true;
}
