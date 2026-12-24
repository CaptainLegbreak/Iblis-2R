struct D2QuestDataStrc {
    unsigned char reserved[17];
    unsigned char active;
    unsigned char padding[2];
    unsigned char state;
};
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0

// 0x1404329D0
bool sub_00000001404329D0(D2QuestDataStrc* quest)
{
    if (quest->state == 0 && quest->active == 1)
        QUESTS_StateDebug(quest, 1);
    return true;
}
