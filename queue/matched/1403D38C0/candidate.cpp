struct Quest {
    unsigned char reserved[17];
    unsigned char active;
    unsigned char padding[2];
    unsigned char state;
};
bool sub_00000001403D3340(void*, Quest*); // 0x1403D3340
void QUESTS_CreateTimer(Quest*, bool (*)(void*, Quest*), int); // 0x14031B570

// 0x1403D38C0
bool sub_00000001403D38C0(Quest* quest)
{
    if (quest->state == 0 && quest->active == 1)
        QUESTS_CreateTimer(quest, sub_00000001403D3340, 20);
    return true;
}
