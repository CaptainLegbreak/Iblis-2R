struct Quest {
    unsigned char reserved[17];
    unsigned char active;
    unsigned char padding[2];
    unsigned char state;
};
bool sub_000000014042B1A0(void*, Quest*); // 0x14042B1A0
void QUESTS_CreateTimer(Quest*, bool (*)(void*, Quest*), int); // 0x1403669E0

// 0x14042B690
bool sub_000000014042B690(Quest* quest)
{
    if (quest->state == 0 && quest->active == 1)
        QUESTS_CreateTimer(quest, sub_000000014042B1A0, 20);
    return true;
}
