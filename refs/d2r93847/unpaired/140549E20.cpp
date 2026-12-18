unsigned char* QUESTS_GetQuestData(void* game, int questId); // 0x0000000140518220

// 0x0000000140549E20
int sub_0000000140549E20(void* game)
{
    const auto quest = QUESTS_GetQuestData(game, 35);
    if (quest && quest[0x31] != 0)
        return 1;
    return 0;
}
