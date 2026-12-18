unsigned char* QUESTS_GetQuestData(void* game, int questId); // 0x0000000140518220

// 0x0000000140547280
int sub_0000000140547280(void* game)
{
    return *reinterpret_cast<const int*>(QUESTS_GetQuestData(game, 35) + 0x2c);
}
