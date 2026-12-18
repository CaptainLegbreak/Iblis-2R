unsigned char* QUESTS_GetQuestData(void* game, int questId); // 0x0000000140518220

// 0x0000000140547200
int sub_0000000140547200(void* game)
{
    return QUESTS_GetQuestData(game, 35)[0x31] == 0;
}
