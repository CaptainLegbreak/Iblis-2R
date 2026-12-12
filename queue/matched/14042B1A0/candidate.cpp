struct Quest {
    unsigned char reserved[17];
    unsigned char active;
    unsigned char padding[2];
    unsigned char state;
};
void QUESTS_StateDebug(Quest*, int); // 0x140367AF0

// 0x14042B1A0
bool sub_000000014042B1A0(void*, Quest* quest)
{
    if (quest->state == 0)
        QUESTS_StateDebug(quest, 1);
    return true;
}
